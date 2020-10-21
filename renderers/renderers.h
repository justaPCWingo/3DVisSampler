#pragma once
#include <vector>
#include "BaseRenderer.h"
#include "PtCloudRenderer.h"
#include "FenceProbeRenderer.h"
#include "VolRayTraceRenderer.h"
#include "VolSliceRenderer.h"

class ExampleGLView;
typedef std::vector<BaseRenderer*> RenderersArray;

inline RenderersArray GetDefaultRenderers(ExampleGLView* glView)
{
    RenderersArray ret;
    ret.push_back(new VolSliceRenderer(glView));
    ret.push_back(new VolRayTraceRenderer(glView));
    ret.push_back(new FenceProbeRenderer(glView));
    ret.push_back(new PtCloudRenderer(glView));
    return ret;
}
