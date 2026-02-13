#include <iostream>
#define GLEW_STATIC 
#include <GL/glew.h>
#include <GLFW/glfw3.h>

// إعدادات أبعاد النافذة
const unsigned int SCR_WIDTH = 900;
const unsigned int SCR_HEIGHT = 700;

// --- GLSL Shaders ---

// Vertex Shader: المسؤول عن معالجة إحداثيات النقاط وتحويلها إلى نظام الشاشة
const char* vertexShaderSource = "#version 330 core\n"
"layout (location = 0) in vec3 aPos;\n"
"void main()\n"
"{\n"
"   gl_Position = vec4(aPos.x, aPos.y, aPos.z, 1.0);\n"
"}\0";

// Fragment Shader: المسؤول عن حساب اللون النهائي لكل بكسل داخل الشكل
const char* fragmentShaderSource = "#version 330 core\n"
"out vec4 FragColor;\n"
"void main()\n"
"{\n"
"   FragColor = vec4(0.2f, 0.8f, 0.2f, 1.0f);\n" // تحديد لون أخضر (RGBA)/////////////////////////
"}\n\0";

// Callback function لتحديث إطار الرسم عند تغيير حجم النافذة
void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    glViewport(0, 0, width, height);
}

// دالة للتحكم بمدخلات المستخدم (Input Handling)
void processInput(GLFWwindow* window)
{
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);
}

int main()
{
    // 1. تهيئة مكتبة GLFW وإعدادات الـ Context
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    // 2. إنشاء نافذة المشروع
    GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "OpenGL Graphics Engine", NULL, NULL);
    if (window == NULL)
    {
        std::cerr << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    // 3. تهيئة مكتبة GLEW للوصول إلى دوال OpenGL الحديثة
    glewExperimental = GL_TRUE;
    if (glewInit() != GLEW_OK) return -1;

    // 4. بناء وتجهيز الـ Shader Program
    unsigned int vertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexShader, 1, &vertexShaderSource, NULL);
    glCompileShader(vertexShader);

    unsigned int fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL);
    glCompileShader(fragmentShader);

    unsigned int shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);
    glLinkProgram(shaderProgram);

    // حذف الشيدرز بعد الربط لتوفير الذاكرة
    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    // 5. تعريف بيانات الرؤوس (Vertices) لرسم المستطيل باستخدام مثلثين
    float vertices[] = {
        -0.7f, -0.4f, 0.0f,
         0.7f, -0.4f, 0.0f,
         0.7f,  0.4f, 0.0f,

         0.7f,  0.4f, 0.0f,
        -0.7f,  0.4f, 0.0f,
        -0.7f, -0.4f, 0.0f
    };

    unsigned int VBO, VAO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    // ربط خصائص الرؤوس (Position Attribute)
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    // 6. حلقة الرسم الأساسية (Render Loop)
    while (!glfwWindowShouldClose(window))
    {
        processInput(window);

        // تنظيف الشاشة بلون خلفية محدد
        glClearColor(0.15f, 0.15f, 0.15f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        // استخدام البرنامج وتفعيل الـ VAO للرسم
        glUseProgram(shaderProgram);
        glBindVertexArray(VAO);
        glDrawArrays(GL_TRIANGLES, 0, 6);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    // تنظيف الموارد قبل إغلاق البرنامج
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteProgram(shaderProgram);

    glfwTerminate();
    return 0;
}