#pragma once

#include "../window.h"

class WindowGLFW : public gapi::Window {
public:
    WindowGLFW(u32 width, u32 height, const std::string& name);
    ~WindowGLFW();

    u0 VSync(bool turn) override;

    bool KeyIsPressed(gapi::KEY key) override;
    bool KeyIsTapped(gapi::KEY key) override;

    u0 GetCursorPosition(double* w, double* h) override;

    Rectanglei GetViewport() const override;
    u0 SetViewport(const Rectanglei& rect, int customDiffK = 0) override;

    bool IsOpen() override;
    u0 SwapDrawingBuffer() override;
    u0 UpdateEventPull() override;

    i32 GetWidth() const override;
    i32 GetHeight() const override;

    i32 GetLogicWidth() const;
    i32 GetLogicHeight() const;
private:
    void* m_Window = nullptr; // GLFW
    Rectanglei m_ViewRect;

    bool m_KeyTapped = false;
    int m_DiffKof = 0;
};
