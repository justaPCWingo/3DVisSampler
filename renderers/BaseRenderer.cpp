#include "BaseRenderer.h"
#include "../ExampleGLView.h"

BaseRenderer::BaseRenderer(ExampleGLView* glView)
    :_initialized(false)
    ,_glView(glView)
{

}

bool BaseRenderer::initialized() const
{
    return _initialized;
}

