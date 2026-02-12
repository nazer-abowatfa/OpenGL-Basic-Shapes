#include <iostream>

// 1.  ÷„Ì‰ «·„ﬂ »« 
// ÌÃ»  ÷„Ì‰ GLEW ﬁ»· GLFW œ«∆„«
#include <GL/glew.h>
#include <GLFW/glfw3.h>

// ≈⁄œ«œ«  «·‰«›–…
const unsigned int SCR_WIDTH = 800;
const unsigned int SCR_HEIGHT = 600;

// --- 2. ﬂÊœ «·„Ÿ··«  (Shaders) ---

// Vertex Shader
// „”ƒÊ·Ì Â  ÕœÌœ „Êﬁ⁄ —ƒÊ” «·„À·À
const char* vertexShaderSource = "#version 330 core\n"
"layout (location = 0) in vec3 aPos;\n"
"void main()\n"
"{\n"
"   gl_Position = vec4(aPos.x, aPos.y, aPos.z, 1.0);\n"
"}\0";

// Fragment Shader
// „”ƒÊ·Ì Â  ÕœÌœ ·Ê‰ «·„À·À (√“—ﬁ)
const char* fragmentShaderSource = "#version 330 core\n"
"out vec4 FragColor;\n"
"void main()\n"
"{\n"
"   FragColor = vec4(0.1f, 0.4f, 0.9f, 1.0f);\n"
"}\n\0";

// œ«·…  ⁄œÌ· √»⁄«œ ‰«›–… «·⁄—÷
void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    glViewport(0, 0, width, height);
}

// œ«·… „⁄«·Ã… «·≈œŒ«· (“— ESC ··≈€·«ﬁ)
void processInput(GLFWwindow* window)
{
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);
}

int main()
{
    // --- 3.  ÂÌ∆… GLFW Ê≈‰‘«¡ «·‰«›–… ---
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

#ifdef APPLE
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

    GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "Blue Triangle", NULL, NULL);
    if (window == NULL)
    {
        std::cout << "›‘· ›Ì ≈‰‘«¡ «·‰«›–…" << std::endl;
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    // --- 4.  ÂÌ∆… GLEW ---
    glewExperimental = GL_TRUE;
    if (glewInit() != GLEW_OK)
    {
        std::cout << "›‘· ›Ì  ÂÌ∆… GLEW" << std::endl;
        return -1;
    }

    // --- 5. ≈‰‘«¡ Ê Ã„Ì⁄ «·‘Ìœ—“ ---

    //  Ã„Ì⁄ Vertex Shader
    unsigned int vertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexShader, 1, &vertexShaderSource, NULL);
    glCompileShader(vertexShader);

    int success;
    char infoLog[512];
    glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success);
    if (!success)
    {
        glGetShaderInfoLog(vertexShader, 512, NULL, infoLog);
        std::cout << infoLog << std::endl;
    }

    //  Ã„Ì⁄ Fragment Shader
    unsigned int fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL);
    glCompileShader(fragmentShader);

    glGetShaderiv(fragmentShader, GL_COMPILE_STATUS, &success);
    if (!success)
    {
        glGetShaderInfoLog(fragmentShader, 512, NULL, infoLog);
        std::cout << infoLog << std::endl;
    }

    // —»ÿ «·‘Ìœ—“ ›Ì »—‰«„Ã Ê«Õœ
    unsigned int shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);
    glLinkProgram(shaderProgram);

    glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success);
    if (!success)
    {
        glGetProgramInfoLog(shaderProgram, 512, NULL, infoLog);
        std::cout << infoLog << std::endl;
    }

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    // --- 6.  ⁄—Ì› ≈Õœ«ÀÌ«  «·„À·À ---
    float vertices[] = {
        -0.5f, -0.5f, 0.0f,
         0.5f, -0.5f, 0.0f,
         0.0f,  0.5f, 0.0f
    };

    // --- 7. ≈‰‘«¡ VAO Ê VBO ---
    unsigned int VBO, VAO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    // —»ÿ »Ì«‰«  «·—ƒÊ” „⁄ «·‘Ìœ—
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    // --- 8. Õ·ﬁ… «·—”„ ---
    while (!glfwWindowShouldClose(window))
    {
        processInput(window);
        // ·Ê‰ «·Œ·›Ì…
        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        // —”„ «·„À·À
        glUseProgram(shaderProgram);
        glBindVertexArray(VAO);
        glDrawArrays(GL_TRIANGLES, 0, 3);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    // --- 9.  ‰ŸÌ› «·–«ﬂ—… ---
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteProgram(shaderProgram);

    glfwTerminate();
    return 0;
}