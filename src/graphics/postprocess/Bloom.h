#pragma once

#include <Buffer.h>
#include <Framebuffer.h>
#include <Shader.h>
#include <VertexArray.h>

class Bloom
{
public:
    Bloom();

    void 
    process(const Framebuffer& scene, 
            int width, 
            int height);

    void 
    bindTexture(GLuint unit = 1) const;

    void 
    reload();

private:
    Framebuffer brightFramebuffer;
    Framebuffer blurFramebuffer;
    Shader brightShader;
    Shader blurShader;
    Buffer screenVBO;
    VertexArray screenVAO;
    bool resultInBright = false;
};
