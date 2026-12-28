#ifndef RENDERER_RESOURCE_H
#define RENDERER_RESOURCE_H
#include "../ShaderIO/RenderPassInfo.h"
#include "../ShaderIO/MaterialTag.h"



struct ResourceRenderPassInfo
{
	PassInputLayoutContext m_passInputContext;
	//shader vector 의 인덱스 표기 정보를 배열 형태로 가짐 그리고 해당 쉐이더 스테이지의 활성 정보를 표기해주어야 함
	eastl::array<uint32_t, static_cast<size_t>(PipeLineStage::COUNT)> pipelines;
	bool validList[static_cast<uint8_t>(PipeLineStage::COUNT)] = { false , false , false ,false , false };
};

struct ResourceMaterialTag
{
	eastl::string materialId;
	uint32_t renderPassIdx;
};

struct ResourceMaterialTagGroup
{	// 렌더 패스를 그대로 넣어도 되지 않는 가 생각할 수도 있지만 테그 매쉬의 테그 id 의 
	// 유연한 관리(해당 테그의 렌더 패스 변경등에서의)를 위해서 필요
	eastl::vector<uint32_t> tagArray;
};


/*
해당 구조에서는 기존 쉐이더 구조에서 동적 구조를 위해 string 기반으로 관리하던
테이블 기반 자원 구조를 렌더러에 올라간 순간에서는 동적일 필요가 없음으로(이미 고정된 상태 파일 업로드)
정수 키(인덱스) 기반의 테이블 구조로 변환하여 렌더러 매니저에 올리는 IO 구조
*/

class RenderResourceManager
{
public:

	// 기존 툴킷 string 기반 key 구조 -> idx 키로 변경 렌더패스가 들고 있는 키는 idx 가 됨
	void LoadResourceData(const char* materialTablePath, const char* renderPassTableFilePath, const char* shaderTableFilePath);
	
	//자원 호출 부 테그-렌더-쉐이더 정보 패스 
	// 특정 테그의 특정 스테이지 정보를 통해 특정 렌더패스의 특정 쉐이더 정보를 받도록 설계
	const ShaderInfo& GetShaderInfoResource(eastl::string tagId ,PipeLineStage stage) const;
	const ShaderInfo& GetShaderInfoResource(uint32_t tagIdx, PipeLineStage stage) const; 

	// 특정 테그의 렌더 패스의 IA 정보 
	const PassInputLayoutContext& GetTagPassLayoutResource(eastl::string tagId) const;
	const PassInputLayoutContext& GetTagPassLayoutResource(uint32_t tagIdx) const;

	//테그 정보 조회용 벡터
	const eastl::vector<uint32_t>& GetMaterialTagIndices(eastl::string tagGroupId) const;
	const eastl::vector<uint32_t>& GetMaterialTagIndices(int tagGroupIdx) const;


	static constexpr const uint32_t INVAILD_PIPE = 0xFFFFFFFF;
	static const ShaderInfo FAULT_SHADER_INFO;

public: // 하드웨어 종속 매서드
	//하드웨어 종속 바인딩 인덱스 호출 함수
	virtual uint32_t GetShaderRenderBindingIdx(eastl::string tagId, PipeLineStage stage);
	virtual uint32_t GetShaderRenderBindingIdx(uint32_t tagIdx, PipeLineStage stage);

private:

	
	/*
		여기서는 material tag 조회를 통한 어떤 렌더 패스를 사용하는지 정보까지의 정수 인덱싱 및 호출 까지의 지원
		+ material 그룹 테이블 과 그룹 내 우선 순위 정도의 자원을 지원
		테그 그룹과 렌더 패스를 직결하기에는 너무 종속성이 크고 정적형태 여기서는 테그 id , idx 둘다 지원 하는 렌더 패스 호출기 필요

		테그 그룹과 테그 정보에 대해서는 인덱싱 테이블을 간접적으로 자원 지원

		여기 보다 이전 작업에서는 매쉬에 대해 테그 그룹을 쪼개어 테그 순서에 맞게 렌더 큐 에 렌더 정보 삽입
		여기 보다 이후 작업에서는 
		렌더 패스에 대해 실제 드라이버에 바인딩 한뒤 바인딩 인덱스와 저장된 인덱에 대해서 테이블 조회 및 호출
		-> 해당 부분은 드라이버 종속작업으로서 해당 추상 렌더 계층이 아닌 하위 드라이버 종속 계층에서 작업이 필요
		-> 이전 렌더 패스의 로드 과정에서 렌더 매니저에 실제 드라이버 바인딩 정보에 대한 테이블 생성해줘야 하는데 
		이는 드라이버 종속 작업이라 계층 분리가 필요함 음.. 해당 기능 만들 때 고민(어떻게 분리하고 기능을 어떻게 추상화 시킬지) 필요
	*/

	eastl::unordered_map< eastl::string, uint32_t> m_materialTagIdRenderPassIdxMap;
	eastl::unordered_map< uint32_t, uint32_t> m_materialTagIdxRenderPassIdxMap;

	eastl::unordered_map< eastl::string, uint32_t> m_materialTagGroupTagIdxMap;

	eastl::vector<ShaderInfo> m_shaderResourceTable;
	eastl::vector<ResourceRenderPassInfo> m_renderPassTable;

	eastl::vector<ResourceMaterialTag> m_tagTable;
	eastl::vector<ResourceMaterialTagGroup> m_tagGroupTable;


};
#endif // !RENDERER_RESOURCE_H
