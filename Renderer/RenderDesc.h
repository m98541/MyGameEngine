#ifndef RENDER_DESC
#define RENDER_DESC

//드라이버 별 종속 바인딩 데이터 구조체
struct DriverBindingDESC;

//해당 정보는 매쉬 랜더자원 바인딩 정보를 불러오기위한 DESC
//추상정보는 RenderResourceManager를 통해 모두 간접 호출 가능함으로 
//tagIdx 만을 가짐 사실상 하드웨어 Desc(이것도 이후에 모두 간접 호출로 설계 될 수 있음) 와 추상 데이터의 연결부

struct RenderDesc {
	struct DriverBindingDESC* driverBindingDesc;
	int tagIdx;
};
#endif // !RENDER_DESC
