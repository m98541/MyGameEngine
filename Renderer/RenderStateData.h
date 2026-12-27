#ifndef RENDER_DATA_H
#define RENDER_DATA_H


//렌더 오브젝트가 렌더링 수행 하는데 필요한 데이터 집합체
// 순수 데이터 집합 셋
// 오브젝트가 이를 컨트롤 함

//스테이트 기반 데이터 핸들링 즉 값을 가지지 않고 스테이트 관리만하는 집합

#include "../ShaderIO/ShaderBase.h"


struct RenderStateData
{
	POLYGON_FILL_MODE drawPolygonFillState;
	POLYGON_CULL_MODE drawPolygonCullState;
	RENDER_TARGET drawRenderTargetState;

};
#endif // !RENDER_DATA_H
