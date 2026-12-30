#ifndef RENDER_OBJECT_H
#define RENDER_OBJECT_H
#include "../ShaderIO/ShaderBase.h"
#include "RenderState.h"
#include "RenderData.h"
#include "RenderDesc.h"

//렌더 데이터에 대한 틀로서 데이터의 명세정보를 다룸
//렌더 패스의 정보를 담음 그리고 데이터는 모델의 각 매쉬마다의 명세의 대응대는 정보를 가짐

//해당 오브젝트의 영역은 매쉬임 즉 큐 관리 상태 및 정보는 여기 관할 대상이 아님
//해당 오브젝트는 런타임 내에서 매쉬의 드로우콜의 정보를 위한 자료임 무조건 자원 매니저에의 
//자원에 대한 read only 참조 만을 지원 하며 생성과 복사가 이뤄지면 안됨(성능 이슈)
//이를 위해 자원 테이블은 런타임 내 유지되며 값의 변화는 테이블내 원본 변화로만 업데이트 필요(비 주기적 업데이트..)
/*
게임 오브젝트가 가지는 정보에 대해서 

하드웨어 종속 바인딩 정보 + 추상 렌더링 데이터 관리 Desc
=> 내부적으로 종속 명세와 추상 명세 나누어 관리 필요함

기하 및 행렬 데이터 및 해당 버퍼관리를 위한 정보data
=> 기하(정점 , 모델 행렬 등) 정보와 해당 정보를 관리하기 위한 인덱스 버퍼 ,버퍼 사이즈 , 오프셋 등의 정보 필요 

렌더링시의 프리미티브의 상태 정보 state
=> 매쉬 렌더링 과정에서의 렌더 방식의 설정

로 나누어 관리하며 이를 렌더 오브젝트가 핸들링 해줘야함.. 매서드 지옥이 될거 같은데;;;
=> 각각에 정보에 대해서 핸들을 따로 만들고 렌더 오브젝트를 통해 이를 받아서(참조 형태로) 사용해야 할듯.. 
이후 이러한 렌더오브젝트를 저장할 큐구조와 해당 큐를 정렬하고(큐의 정렬) 
읽어 실제적으로 바인딩을 수행하여 드로우콜을 날리는 방식의 렌더러

+ 렌더 타겟 등 개별 오브젝트가 가지지 않아도 되는 정보는 렌더 큐에서 설정 되어 관리되록 변경 필요함

*/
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
	
	RenderState m_state;
};

#endif // !RENDER_OBJECT_H
