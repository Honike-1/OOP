#pragma once

#include <windows.h>
#include <functional>
#include <string>
#include "shapes/shape.h"

class MyEditor {
    private:
        static MyEditor* instance;

        static const int N = 107;
        Shape* pcshape[N];
        int shapeCount;
        Shape* currentShape;
        int currentType;
        bool isDrawing;
        long startX, startY;
        int selectedIndex;

        MyEditor();
        ~MyEditor();
        std::function<void(const Shape&)> onShapeAdded;

    public:
        MyEditor(const MyEditor&) = delete;
        MyEditor& operator=(const MyEditor&) = delete;

        static MyEditor* GetInstance();
        static void DestroyInstance();

        void Start(int type);
        int  GetType() const { return currentType; }

        void OnLButtonDown(HWND hwnd, long x, long y);
        void OnMouseMove(HWND hwnd, long x, long y);
        void OnLButtonUp(HWND hwnd);
        void OnPaint(HDC hdc);

        void SetOnShapeAdded(std::function<void(const Shape&)> cb) { onShapeAdded = cb; }
        int  Count() const { return shapeCount; }
        const Shape* At(int i) const { return pcshape[i]; }

        void Select(int index);
        int  Selected() const { return selectedIndex; }
        bool Remove(int index);
        void Clear();
        bool SaveToFile(const wchar_t* path) const;
        bool LoadFromFile(const wchar_t* path);
};