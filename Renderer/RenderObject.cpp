#include "RenderObject.h"



void RenderObject::SetPolygonFillMode(POLYGON_FILL_MODE polygonMode)
{
	m_state.drawPolygonFillState = polygonMode;
}

void RenderObject::SetPolygonCullMOde(POLYGON_CULL_MODE polygonMode)
{
	m_state.drawPolygonCullState = polygonMode;
}


void RenderObject::SetRenderTarget(RENDER_TARGET renderTarget)
{
	m_state.drawRenderTargetState = renderTarget;
}