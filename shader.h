#ifndef SHADER_H
#define SHADER_H

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <unordered_map>


#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>

class Shader
{
public:
    Shader(std::string VertexShaderFilePath, std::string FragmentShaderFilePath);
    ~Shader();

    void Bind() const;
    void Unbind() const;

    void setUniform3fv(const std::string& name, const glm::vec3 vector);
    void setUniformMat4f(const std::string& name, const glm::mat4 matrix);

private:
    GLuint LoadShaders(const std::string vertex_file_path,const std::string fragment_file_path);
    unsigned int GetUniformLocation(const std::string &name);

    std::string m_VertexShaderFilePath;
    std::string m_FragmentShaderFilePath;
    unsigned int m_RendererID;
    std::unordered_map<std::string, int> m_UniformLocationCache;
};

#endif
