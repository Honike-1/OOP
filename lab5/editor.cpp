#include "editor.h"
#include <new>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include "resource.h"
#include "shapes/point.h"
#include "shapes/line.h"
#include "shapes/rectangle.h"
#include "shapes/ellipse.h"
#include "shapes/dotsline.h"
#include "shapes/cube.h"

namespace {
    struct ShapeFactory {
        int id;
        Shape* (*create)();
    };

    const ShapeFactory kFactories[] = {
        { IDM_POINT,     []() -> Shape* { return new Point(); } },
        { IDM_LINE,      []() -> Shape* { return new Line(); } },
        { IDM_RECTANGLE, []() -> Shape* { return new Rect(); } },
        { IDM_ELLIPSE,   []() -> Shape* { return new Ell(); } },
        { IDM_DOTSLINE,  []() -> Shape* { return new DotsLine(); } },
        { IDM_CUBE,      []() -> Shape* { return new Cube(); } },
    };
    const int kFactoryCount = sizeof(kFactories) / sizeof(kFactories[0]);
}

static Shape* CreateShape(int type) {
    for (int i = 0; i < kFactoryCount; ++i) {
        if (kFactories[i].id == type) return kFactories[i].create();
    }
    return nullptr;
}

static Shape* CreateShapeByName(const std::wstring& name) {
    for (int i = 0; i < kFactoryCount; ++i) {
        Shape* s = kFactories[i].create();
        if (name == s->Name()) return s;
        delete s;
    }
    return nullptr;
}

MyEditor* MyEditor::instance = nullptr;

MyEditor* MyEditor::GetInstance() {
    if (!instance) {
        instance = new (std::nothrow) MyEditor();
    }
    return instance;
}

void MyEditor::DestroyInstance() {
    delete instance;
    instance = nullptr;
}

MyEditor::MyEditor()
    : shapeCount(0), currentShape(nullptr),
      currentType(0), isDrawing(false), startX(0), startY(0), selectedIndex(-1) {
    for (int i = 0; i < N; ++i) {
        pcshape[i] = nullptr;
    }
}

MyEditor::~MyEditor() {
    for (int i = 0; i < shapeCount; ++i) {
        delete pcshape[i];
    }
    delete currentShape;
}

void MyEditor::Start(int type) {
    if (!isDrawing) currentType = type;
}

void MyEditor::OnLButtonDown(HWND hwnd, long x, long y) {
    if (!currentType || isDrawing || shapeCount >= N) return;

    currentShape = CreateShape(currentType);
    if (!currentShape) return;

    isDrawing = true;
    SetCapture(hwnd);
    startX = x;
    startY = y;
    currentShape->Set(x, y, x, y);

    HDC hdc = GetDC(hwnd);
    SetROP2(hdc, R2_NOTXORPEN);
    currentShape->Draw(hdc);
    ReleaseDC(hwnd, hdc);
}

void MyEditor::OnMouseMove(HWND hwnd, long x, long y) {
    if (!isDrawing || !currentShape) return;

    HDC hdc = GetDC(hwnd);
    SetROP2(hdc, R2_NOTXORPEN);

    currentShape->Draw(hdc);
    currentShape->Set(startX, startY, x, y);
    currentShape->Draw(hdc);

    ReleaseDC(hwnd, hdc);
}

void MyEditor::OnLButtonUp(HWND hwnd) {
    if (!isDrawing || !currentShape) return;

    isDrawing = false;
    ReleaseCapture();

    HDC hdc = GetDC(hwnd);
    SetROP2(hdc, R2_NOTXORPEN);
    currentShape->Draw(hdc);

    SetROP2(hdc, R2_COPYPEN);
    currentShape->Show(hdc);
    ReleaseDC(hwnd, hdc);

    pcshape[shapeCount++] = currentShape;
    currentShape = nullptr;

    if (onShapeAdded) {
        onShapeAdded(*pcshape[shapeCount - 1]);
    }
}

void MyEditor::OnPaint(HDC hdc) {
    for (int i = 0; i < shapeCount; ++i) {
        pcshape[i]->Show(hdc);
    }
}

void MyEditor::Select(int index) {
    if (index < 0 || index >= shapeCount) index = -1;

    if (selectedIndex >= 0 && selectedIndex < shapeCount) {
        pcshape[selectedIndex]->SetSelected(false);
    }
    selectedIndex = index;
    if (selectedIndex >= 0) {
        pcshape[selectedIndex]->SetSelected(true);
    }
}

bool MyEditor::Remove(int index) {
    if (isDrawing || index < 0 || index >= shapeCount) return false;

    if (selectedIndex == index) selectedIndex = -1;
    else if (selectedIndex > index) --selectedIndex;

    delete pcshape[index];
    for (int i = index; i < shapeCount - 1; ++i) {
        pcshape[i] = pcshape[i + 1];
    }
    pcshape[--shapeCount] = nullptr;
    return true;
}

void MyEditor::Clear() {
    for (int i = 0; i < shapeCount; ++i) {
        delete pcshape[i];
        pcshape[i] = nullptr;
    }
    shapeCount = 0;
    selectedIndex = -1;
}

static std::string ToUtf8(const wchar_t* ws) {
    int n = WideCharToMultiByte(CP_UTF8, 0, ws, -1, nullptr, 0, nullptr, nullptr);
    if (n <= 1) return std::string();
    std::string s(n - 1, '\0');
    WideCharToMultiByte(CP_UTF8, 0, ws, -1, &s[0], n, nullptr, nullptr);
    return s;
}

static std::wstring FromUtf8(const std::string& s) {
    if (s.empty()) return std::wstring();
    int n = MultiByteToWideChar(CP_UTF8, 0, s.c_str(), (int)s.size(), nullptr, 0);
    if (n <= 0) return std::wstring();
    std::wstring w(n, L'\0');
    MultiByteToWideChar(CP_UTF8, 0, s.c_str(), (int)s.size(), &w[0], n);
    return w;
}

bool MyEditor::SaveToFile(const wchar_t* path) const {
    std::ofstream f(path, std::ios::out | std::ios::trunc);
    if (!f) return false;

    for (int i = 0; i < shapeCount; ++i) {
        long x1, y1, x2, y2;
        pcshape[i]->Get(x1, y1, x2, y2);
        f << ToUtf8(pcshape[i]->Name()) << ';'
          << x1 << ' ' << y1 << ' ' << x2 << ' ' << y2 << '\n';
    }
    return f.good();
}

bool MyEditor::LoadFromFile(const wchar_t* path) {
    if (isDrawing) return false;

    std::ifstream f(path);
    if (!f) return false;

    std::vector<Shape*> loaded;
    std::string line;
    bool first = true;

    while ((int)loaded.size() < N && std::getline(f, line)) {
        if (first) {
            first = false;
            if (line.size() >= 3 && (unsigned char)line[0] == 0xEF &&
                (unsigned char)line[1] == 0xBB && (unsigned char)line[2] == 0xBF) {
                line.erase(0, 3);
            }
        }
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty()) continue;

        size_t pos = line.find(';');
        if (pos == std::string::npos) continue;

        std::istringstream in(line.substr(pos + 1));
        long x1, y1, x2, y2;
        if (!(in >> x1 >> y1 >> x2 >> y2)) continue;

        Shape* s = CreateShapeByName(FromUtf8(line.substr(0, pos)));
        if (!s) continue;

        s->Set(x1, y1, x2, y2);
        loaded.push_back(s);
    }

    if (loaded.empty()) return false;

    Clear();
    for (size_t i = 0; i < loaded.size(); ++i) {
        pcshape[shapeCount++] = loaded[i];
    }
    return true;
}