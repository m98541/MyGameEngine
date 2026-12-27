#ifndef RENDER_OBJECT_H
#define RENDER_OBJECT_H
#include "../ShaderIO/ShaderBase.h"
#include "RenderStateData.h"
//렌더 데이터에 대한 틀로서 데이터의 명세정보를 다룸
//렌더 패스의 정보를 담음 그리고 데이터는 모델의 각 매쉬마다의 명세의 대응대는 정보를 가짐

class RenderObject 
{
public:
	//void SetPrimitiveTopology(PRIMITIVE_TOPOLOGY topology); 입력 계층의 토폴로지 정보 제어는 일단 비활성
	void SetPolygonFillMode(POLYGON_FILL_MODE polygonMode);
	void SetPolygonCullMOde(POLYGON_CULL_MODE polygonMode);
	void SetRenderTarget(RENDER_TARGET renderTarget);


private:
	//현재 렌더러의 경우 이미 렌더패스가 정적 테이블 형태로 지정된 상태임
	//기존에 문자열 기반의 경우 동적으로 인해 구성 => 현재 구성에서는 정수형 기반 
	// |=> 이거는 렌더 매니저 관리하고 | 렌더 IO에서는 부여
	//이후 렌더 큐 정렬 기준으로 작동 예정
	int m_renderPassId;
	RenderStateData m_state;
};

#endif // !RENDER_OBJECT_H
