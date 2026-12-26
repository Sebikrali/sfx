#include "sfx/Shader.hpp"
#include "sfx/AssetManager.hpp"

std::string loadFile(const std::string& path) {
    std::ifstream in(path);
    if (!in) {
        // TODO: Implement proper error handling
        throw std::runtime_error("Unable to read shader '" + path + "'");
    }

    std::stringstream buffer;
    buffer << in.rdbuf();
    return buffer.str();
}

void checkForErrors(unsigned int id, const std::string& type, const std::string& path) {
    int  success;
    // NOTE: This hardcoded value can also be queried with glGetShaderiv(..., GL_INFO_LOG_LENGTH, &len).
    char infoLog[1024];
    if (type != "program") {
        glGetShaderiv(id, GL_COMPILE_STATUS, &success);
        if (!success) {
            glGetShaderInfoLog(id, 1024, NULL, infoLog);
            std::cout << "[Shader] Error: " << type << " shader ('" << path << "') compilation failed\n" << infoLog << "\n";
            throw std::runtime_error("Unable to compile shader '" + path + "'");
        }
    } else {
        glGetProgramiv(id, GL_LINK_STATUS, &success);
        if (!success) {
            glGetProgramInfoLog(id, 1024, NULL, infoLog);
            std::cout << "[Shader] Error: shader program linking failed\n" << infoLog << "\n";
            throw std::runtime_error("Unable to link shader '" + path + "'");
        }
    }
}


Shader::Shader(const std::string& vertexPathOrSrc, const std::string& fragmentPathOrSrc, const std::vector<ShaderDefine>& defines, bool arePaths) {
    std::string vertexShaderSource, fragmentShaderSource; 
    if (arePaths) {
        vertexShaderSource = loadFile(vertexPathOrSrc);
        fragmentShaderSource = loadFile(fragmentPathOrSrc);
    } else {
        vertexShaderSource = vertexPathOrSrc;
        fragmentShaderSource = fragmentPathOrSrc;
    }

    if (!defines.empty()) {
        std::string vertexDefines;
        std::string fragmentDefines;
        for (const auto& define : defines) {
            switch (define.type) {
                case VERT:
                    vertexDefines += std::format("#define {} {}\n", define.name, define.value);
                    break;
                case FRAG:
                    fragmentDefines += std::format("#define {} {}\n", define.name, define.value);
                    break;
            }
        }

        if (!vertexDefines.empty()) {
            vertexShaderSource.reserve(vertexDefines.size());
            vertexShaderSource.insert(vertexShaderSource.begin(), vertexDefines.begin(), vertexDefines.end());
        }
        if (!fragmentDefines.empty()) {
            auto secondLineStart = fragmentShaderSource.begin() + fragmentShaderSource.find_first_of('\n') + 1;
            std::string tmp;
            tmp.reserve(fragmentShaderSource.size() + fragmentDefines.size());
            tmp.insert(tmp.begin(), fragmentShaderSource.begin(), secondLineStart);
            tmp.insert(tmp.end(), fragmentDefines.begin(), fragmentDefines.end());
            tmp.insert(tmp.end(), secondLineStart, fragmentShaderSource.end());

            fragmentShaderSource.clear();
            fragmentShaderSource.reserve(tmp.size());
            fragmentShaderSource.insert(fragmentShaderSource.begin(), tmp.begin(), tmp.end());
        }
    }

    const char* pvertexShaderSource = vertexShaderSource.c_str();
    const char* pfragmentShaderSource = fragmentShaderSource.c_str();

    unsigned int vertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexShader, 1, &pvertexShaderSource, NULL);
    glCompileShader(vertexShader);
    checkForErrors(vertexShader, "vertex", (arePaths) ? vertexPathOrSrc : "source");

    unsigned int fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, &pfragmentShaderSource, NULL);
    glCompileShader(fragmentShader);
    checkForErrors(fragmentShader, "fragment", (arePaths) ? fragmentPathOrSrc : "source");

    m_program = glCreateProgram();
    glAttachShader(m_program, vertexShader);
    glAttachShader(m_program, fragmentShader);
    glLinkProgram(m_program);
    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);  
    checkForErrors(m_program, "program", "");
}

Shader::~Shader() {
    glDeleteProgram(m_program);
}

std::shared_ptr<Shader> Shader::Default() {
    std::span<uint8_t> vertexShaderSrc = AssetManager::getShader("default.vert");
    std::span<uint8_t> fragmentShaderSrc = AssetManager::getShader("default.frag");
    // HACK: the shader should also accept spans of uint8_t or other string types
    std::string test(vertexShaderSrc.begin(), vertexShaderSrc.end());
    std::string test2(fragmentShaderSrc.begin(), fragmentShaderSrc.end());
    return std::make_shared<Shader>(test, test2, std::vector<ShaderDefine>{}, false);
}

std::shared_ptr<Shader> Shader::TextShader() {
    std::span<uint8_t> vertexShaderSrc = AssetManager::getShader("text.vert");
    std::span<uint8_t> fragmentShaderSrc = AssetManager::getShader("text.frag");
    // HACK: the shader should also accept spans of uint8_t or other string types
    std::string test(vertexShaderSrc.begin(), vertexShaderSrc.end());
    std::string test2(fragmentShaderSrc.begin(), fragmentShaderSrc.end());
    return std::make_shared<Shader>(test, test2, std::vector<ShaderDefine>{}, false);
}

void Shader::use() const {
    glUseProgram(m_program);
}

void Shader::setUniform(const std::string& name, bool value) {
    glUniform1i(getLocation(name), value);
}

void Shader::setUniform(const std::string& name, int value) {
    glUniform1i(getLocation(name), value);
}

void Shader::setUniform(const std::string& name, float value) {
    glUniform1f(getLocation(name), value);
}

void Shader::setUniform(const std::string& name, glm::vec2 vector) {
    glUniform2fv(getLocation(name), 1, glm::value_ptr(vector));
}

void Shader::setUniform(const std::string& name, glm::vec3 vector) {
    glUniform3fv(getLocation(name), 1, glm::value_ptr(vector));
}

void Shader::setUniform(const std::string& name, glm::vec4 vector) {
    glUniform4fv(getLocation(name), 1, glm::value_ptr(vector));
}

void Shader::setUniform(const std::string& name, glm::mat3 matrix) {
    glUniformMatrix3fv(getLocation(name), 1, GL_FALSE, glm::value_ptr(matrix));
}

void Shader::setUniform(const std::string& name, glm::mat4 matrix) {
    glUniformMatrix4fv(getLocation(name), 1, GL_FALSE, glm::value_ptr(matrix));
}

void Shader::setUniform(const std::string& name, const PointLight& light) {
    glUniform4fv(getLocation(name + ".pos"), 1, glm::value_ptr(light.pos));
    glUniform4fv(getLocation(name + ".color"), 1, glm::value_ptr(light.color));
    glUniform4fv(getLocation(name + ".attenuation"), 1, glm::value_ptr(light.attenuation));
}

void Shader::setUniform(const std::string& name, const DirLight& light) {
    glUniform4fv(getLocation(name + ".direction"), 1, glm::value_ptr(light.direction));
    glUniform4fv(getLocation(name + ".color"), 1, glm::value_ptr(light.color));
}

void Shader::setUniform(const std::string& name, const SpotLight& light) {
    glUniform4fv(getLocation(name + ".pos"), 1, glm::value_ptr(light.pos));
    glUniform4fv(getLocation(name + ".direction"), 1, glm::value_ptr(light.direction));
    glUniform4fv(getLocation(name + ".color"), 1, glm::value_ptr(light.color));
}


GLint Shader::getLocation(const std::string& name) {
    return glGetUniformLocation(m_program, name.c_str());
}

