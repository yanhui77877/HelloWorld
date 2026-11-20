#pragma once

#include <Framebuffer.h>

class MsaaFramebuffer
{
public:
    explicit MsaaFramebuffer(int samples = 4);
    ~MsaaFramebuffer();

    MsaaFramebuffer(const MsaaFramebuffer&) = delete;
    MsaaFramebuffer& operator=(const MsaaFramebuffer&) = delete;
    MsaaFramebuffer(MsaaFramebuffer&&) = delete;
    MsaaFramebuffer& operator=(MsaaFramebuffer&&) = delete;

    void resize(int width, int height);
    void bind() const;
    void resolveTo(Framebuffer& target) const;

private:
    GLuint id = 0;
    GLuint colorBuffer = 0;
    GLuint depthBuffer = 0;
    int samples;
    int width = 0;
    int height = 0;
};
