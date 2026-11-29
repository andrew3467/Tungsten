//
// Created by Andrew Graser on 11/9/2024.
//

#include "Window.h"

#include "Engine.h"
#include "Tungsten/Renderer/Renderer.h"


namespace Tungsten {
    //GLFW Error callback
    void GLFWErrorCallback(int code, const char* description)
    {
        TUNGSTEN_ERROR("GLFW Error {0}: {1}", code, description);
    }

    bool sGLFWInitialized = false;
    void InitGLFW() {
        glfwSetErrorCallback(GLFWErrorCallback);

        int success = glfwInit();
        TUNGSTEN_ASSERT(success, "Failed to initialize GLFW3");

        glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
        glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
        
        glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

        sGLFWInitialized = true;
    }

    Window::Window(const WindowProps &props)
    {
        mData.Width = props.Width;
        mData.Height = props.Height;
        mData.Title = props.Title;

        mData.VSync = true;


        if(!sGLFWInitialized)
        {
            InitGLFW();
        }

        GLFWmonitor* monitor = glfwGetPrimaryMonitor();
        const GLFWvidmode* mode = glfwGetVideoMode(monitor);

        glfwWindowHint(GLFW_RED_BITS, mode->redBits);
        glfwWindowHint(GLFW_GREEN_BITS, mode->greenBits);
        glfwWindowHint(GLFW_BLUE_BITS, mode->blueBits);
        glfwWindowHint(GLFW_REFRESH_RATE, mode->refreshRate);

        mWindow = glfwCreateWindow(mData.Width, mData.Height, mData.Title.c_str(), nullptr, nullptr);
        TUNGSTEN_ASSERT(mWindow, "Failed to create GLFW window");

        glfwMakeContextCurrent(mWindow);
        glfwSetWindowUserPointer(mWindow, &mData);

        glfwSetWindowCloseCallback(mWindow, [](GLFWwindow* window)
        {
            Engine::Get().Close();
        });

        glfwSetWindowSizeCallback(mWindow, [](GLFWwindow *window, int width, int height)
        {
            auto data = (WindowData*)glfwGetWindowUserPointer(window);
            data->Width = width;
            data->Height = height;

            Renderer::SetViewport(0, 0, width, height);
        });
    }

    Window::~Window() {
        glfwDestroyWindow(mWindow);
    }

    bool Window::ShouldClose()
    {
        return glfwWindowShouldClose(mWindow);
    }

    void Window::Update()
    {
        glfwPollEvents();
        glfwSwapBuffers(mWindow);
    }

    void Window::ToggleCursor(bool b)
    {
        glfwSetInputMode((GLFWwindow*)mWindow, GLFW_CURSOR, b ? GLFW_CURSOR_NORMAL : GLFW_CURSOR_DISABLED);
    }
} // Tungsten