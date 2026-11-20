#include <MsaaFramebuffer.h>

#include <stdexcept>
#include <iostream>
MsaaFramebuffer::MsaaFramebuffer(int samples)
    : samples(samples)
{
    GLint maxSamples = 0;
    glGetIntegerv(GL_MAX_SAMPLES, &maxSamples);
    if (samples <= 0 || samples > maxSamples)
        throw std::invalid_argument("Requested MSAA sample count is unsupported");

    glGenFramebuffers(1, &id);
    bind();
    glGenRenderbuffers(1, &colorBuffer);
    glGenRenderbuffers(1, &depthBuffer);
    glBindRenderbuffer(GL_RENDERBUFFER, colorBuffer);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_RENDERBUFFER, colorBuffer);
    glBindRenderbuffer(GL_RENDERBUFFER, depthBuffer);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, depthBuffer);
    glBindRenderbuffer(GL_RENDERBUFFER, 0);
    glDrawBuffer(GL_COLOR_ATTACHMENT0);
    glReadBuffer(GL_COLOR_ATTACHMENT0);
    Framebuffer::bindDefault();
}

MsaaFramebuffer::~MsaaFramebuffer()
{
    glDeleteFramebuffers(1, &id);
    glDeleteRenderbuffers(1, &colorBuffer);
    glDeleteRenderbuffers(1, &depthBuffer);
}

void
MsaaFramebuffer::resize(int newWidth, 
                        int newHeight)
{
    if (newWidth <= 0 || newHeight <= 0)
        throw std::invalid_argument("MSAA dimensions must be positive");
    if (width == newWidth && height == newHeight)
        return;

    bind();
    glBindRenderbuffer(GL_RENDERBUFFER, colorBuffer);
    glRenderbufferStorageMultisample(GL_RENDERBUFFER, samples, GL_RGBA16F, newWidth, newHeight);
    glBindRenderbuffer(GL_RENDERBUFFER, depthBuffer);
    glRenderbufferStorageMultisample(GL_RENDERBUFFER, samples, GL_DEPTH_COMPONENT24, newWidth, newHeight);

    GLenum status = glCheckFramebufferStatus(GL_FRAMEBUFFER);
    glBindRenderbuffer(GL_RENDERBUFFER, 0);
    Framebuffer::bindDefault();
    if (status != GL_FRAMEBUFFER_COMPLETE)
        throw std::runtime_error("MSAA framebuffer is incomplete");

    width = newWidth;
    height = newHeight;
}

void
MsaaFramebuffer::bind() const
{
    glBindFramebuffer(GL_FRAMEBUFFER, id);
}

void
MsaaFramebuffer::resolveTo(Framebuffer& target) const
{
    if (width <= 0 || height <= 0)
        throw std::runtime_error("Resize MSAA framebuffer before resolving");

    target.resize(width, height);
    glBindFramebuffer(GL_READ_FRAMEBUFFER, id);
    target.bindDraw();
    glBlitFramebuffer(
        0, 0, width, height,
        0, 0, width, height,
        GL_COLOR_BUFFER_BIT, GL_NEAREST
    );
    Framebuffer::bindDefault();
}
