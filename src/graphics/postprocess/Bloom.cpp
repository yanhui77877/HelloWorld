#include <Bloom.h>
#include <algorithm>
#include <stdexcept>
#include <utility>

Bloom::Bloom()
    : brightShader(HELLO_SHADER_DIR "/screen.vert", HELLO_SHADER_DIR "/bright.frag"),
      blurShader(HELLO_SHADER_DIR "/screen.vert", HELLO_SHADER_DIR "/blur.frag"),
      screenVBO(GL_ARRAY_BUFFER)
{
    const float screenVertices[] = {
        -1.0f, -1.0f, 0.0f, 0.0f,
         1.0f, -1.0f, 1.0f, 0.0f,
         1.0f,  1.0f, 1.0f, 1.0f,
        -1.0f, -1.0f, 0.0f, 0.0f,
         1.0f,  1.0f, 1.0f, 1.0f,
        -1.0f,  1.0f, 0.0f, 1.0f
    };

    screenVAO.bind();
    screenVBO.upload(sizeof(screenVertices), screenVertices);
    screenVAO.setAttribute(0, 2, GL_FLOAT, GL_FALSE, 4*sizeof(float), 0);
    screenVAO.setAttribute(1, 2, GL_FLOAT, GL_FALSE, 4*sizeof(float), 2*sizeof(float));

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    VertexArray::unbind();
}

void
Bloom::process(const Framebuffer& scene, 
               int width,
               int height)
{
    if (width <= 0 || height <= 0)
        throw std::invalid_argument("Bloom dimensions must be positive");

    int bloomWidth = std::max(1, width/2);
    int bloomHeight = std::max(1, height/2);
    brightFramebuffer.resize(bloomWidth, bloomHeight);
    blurFramebuffer.resize(bloomWidth, bloomHeight);

    glDisable(GL_DEPTH_TEST);
    glDisable(GL_CULL_FACE);
    glDisable(GL_FRAMEBUFFER_SRGB);
    glViewport(0, 0, bloomWidth, bloomHeight);

    brightFramebuffer.bind();
    brightShader.use();
    scene.bindColorTexture(0);
    brightShader.setInt("screenTexture", 0);
    brightShader.setFloat("threshold", 0.5f);
    screenVAO.bind();
    glDrawArrays(GL_TRIANGLES, 0, 6);

    Framebuffer* source = &brightFramebuffer;
    Framebuffer* target = &blurFramebuffer;
    blurShader.use();
    blurShader.setInt("screenTexture", 0);

    for (int pass = 0; pass < 12; ++pass)
    {
        target->bind();
        source->bindColorTexture(0);
        glDrawArrays(GL_TRIANGLES, 0, 6);
        std::swap(source, target);
    }

    resultInBright = source == &brightFramebuffer;
    VertexArray::unbind();
    Framebuffer::bindDefault();
    glViewport(0, 0, width, height);
}

void
Bloom::bindTexture(GLuint unit) const
{
    if (resultInBright)
        brightFramebuffer.bindColorTexture(unit);
    else
        blurFramebuffer.bindColorTexture(unit);
}

void
Bloom::reload()
{
    brightShader.reload();
    blurShader.reload();
}
