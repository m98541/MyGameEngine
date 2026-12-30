#ifndef RENDER_DATA_H
#define RENDER_DATA_H


//렌더링시의 출력할 매시의 프리미티브의 상태 정보 state
//= > 매쉬 렌더링 과정에서의 렌더 방식의 설정
//스테이트 기반 데이터 핸들링 즉 값을 가지지 않고 스테이트 관리만하는 집합
/*
패스별 종속 구조 state 는 기본 셋이 그대로 일단 들어가고 엔진에서 이후 변경 가능한 구조로
이후 GUI 시스템 도입이 필수적이겠네..
*/
#include "../ShaderIO/ShaderBase.h"


struct RenderState
{
	POLYGON_FILL_MODE drawPolygonFillState;
	POLYGON_CULL_MODE drawPolygonCullState;
	PRIMITIVE_TOPOLOGY drawTopologyType;
};
#endif // !RENDER_DATA_H
