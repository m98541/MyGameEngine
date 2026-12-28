#include "RendererResourceManager.h"

#include "../ShaderIO/RenderPassInfoIO.h"
#include "../ShaderIO/ShaderInfoIO.h"

#include "../StringFormat/StringFormatAssert.h"

void RenderResourceManager::LoadResourceData(
	const char* materialTableFilePath,
	const char* renderPassTableFilePath,
	const char* shaderTableFilePath	
)
{

	/*
	메터리 테이블 먼저 가져옴 
	메터리얼은 기존 체계 그대로 사용 
	랜더 패스와 쉐이더 조회 에 대하여서만 정수화 및 테이블 구조 선형화(벡터구조로 변경) 필요
	*/

	// 렌더패스 정수화 테그 테이블 다시 만들어야함
	// 해당 매니저는 결국 최종적인 렌더러가 문자열 기반의 map 테이블을 조회하는 일을 없게 해줘야함
	// 모델 오브젝트 자체는 메터리얼 테그를 가지고 있더라도 최종 렌더 오브젝트는 이를 통해 패스 를 조회하면 안됨 
	// 해당 렌더자원 매니저가 미리 조회 정리하여 렌더 오브젝트는 정수 인덱스 형태로 렌더 매니저가 빠르게 렌더 타겟을 결정시켜
	// 드로우콜 을 날릴 수 있도록 렌더 오브젝트 읽고 => 드로우콜 까지의 오버해드를 줄여내는게 목적임

	MaterialTagGroupTableIO materialTable;
	materialTable.ReadInfo(materialTableFilePath);

	RenderPassInfoIO renderPassTable;
	renderPassTable.ReadRenderPassInfo(renderPassTableFilePath);

	ShaderInfoIO shaderTable;
	shaderTable.ReadShaderInfo(shaderTableFilePath);

	eastl::unordered_map<eastl::string_view, int> renderPassResourceIndexView;
	eastl::unordered_map<eastl::string_view, int> shaderResourceIndexView;

	//쉐이더 정보 먼저 생성 적재 후 렌더 패스 생성 필요
	const eastl::vector<eastl::string> shaderStringIdList = shaderTable.GetShaderIdList();
	shaderResourceIndexView.reserve(shaderStringIdList.size());
	m_shaderResourceTable.reserve(shaderStringIdList.size());

	ShaderInfo* shaderInfoPtr = nullptr;
	int shaderIdx = 0;
	for (eastl::string shaderStringId : shaderStringIdList)
	{
		shaderTable.FindShader(shaderStringId , &shaderInfoPtr);
		m_shaderResourceTable[shaderIdx] = *shaderInfoPtr;
		renderPassResourceIndexView[shaderStringId] = shaderIdx;
		shaderIdx++;
	}


	//렌더 패스 생성 적재
	const eastl::vector<eastl::string> renderPassStringIdList = renderPassTable.GetRenderPassIdList();
	renderPassResourceIndexView.reserve(renderPassStringIdList.size());
	m_renderPassTable.reserve(renderPassStringIdList.size());

	int renderPassIdx = 0;
	for (eastl::string renderPassStringId :  renderPassStringIdList)
	{

		RenderPassInfo renderPassInfoData;

		ResourceRenderPassInfo rendererResourceRenderPass;

		SF_ASSERTE(
			!renderPassTable.FindRenderPass(renderPassStringId, renderPassInfoData),
			"RenderPass ID(String type) not found in RenderPassTable. "
		);
		renderPassInfoData.GetPassInputLayoutInfo(rendererResourceRenderPass.m_passInputContext);
		
		//렌더 패스 상세 적재
		for (PipeLineStage stage = PipeLineStage::Vertex, int stageIdx = 0; 
			stage != PipeLineStage::COUNT; 
			++stage , ++stageIdx)
		{
			if (!renderPassInfoData.IsValidStage(stage))
			{
				rendererResourceRenderPass.pipelines[stageIdx] = INVAILD_PIPE;
				rendererResourceRenderPass.validList[stageIdx] = false;
			}
			else
			{
				//쉐이더 정보 기존 스트링 정보를 통해 위의 테이블을 통해 받아온 인덱스로 이관 작업
				eastl::string shaderName;
				renderPassInfoData.GetShaderId(stage, shaderName);
				rendererResourceRenderPass.pipelines[stageIdx] = shaderResourceIndexView[shaderName];
				rendererResourceRenderPass.validList[stageIdx] = true;
			}

		}

		m_renderPassTable[renderPassIdx] = rendererResourceRenderPass;
		renderPassResourceIndexView[renderPassStringId] = renderPassIdx;
		renderPassIdx++;
	}

	

	//메터리얼 테그 와 인덱스 테이블 정보 적재
	/*
	해당 부분에서는 테그 그룹과 테그 idx간의 빠른 인덱싱을 위한 자원을 적재 및 
	테그 와 렌더 패스 간의 직결 인덱싱 정보 적재 <= 해당 객체의 주요 기능점 
	(테그 그룹 - 테그)는 렌더러의 작동을 위한 간접 자원 제공에 가까움
	*/


	int tagGroupIdx = 0;
	int tagTableIdx = 0;
	m_tagGroupTable.reserve(materialTable.tagGroupTable.size());
	
	for (const auto& tagGroup : materialTable.tagGroupTable)
	{
		ResourceMaterialTagGroup resourceMaterialTagGroup;
		resourceMaterialTagGroup.tagArray.reserve(tagGroup.second.tagGroup.size());

		int tagGroupArrayIdx = 0;
		for (MaterialTag tag : tagGroup.second.tagGroup)
		{
			ResourceMaterialTag resourceTag;
			resourceTag.materialId = tag.materialTag;
			resourceTag.renderPassIdx = renderPassResourceIndexView[tag.renderPassId];
			m_tagTable.push_back(resourceTag);
			m_materialTagIdRenderPassIdxMap[resourceTag.materialId] = resourceTag.renderPassIdx;
			m_materialTagIdxRenderPassIdxMap[tagTableIdx] = resourceTag.renderPassIdx;

			resourceMaterialTagGroup.tagArray[tagGroupArrayIdx] = tagTableIdx;
			
			tagGroupArrayIdx++;
			tagTableIdx++;
		}
		
		m_tagGroupTable[tagGroupIdx] = resourceMaterialTagGroup;
		m_materialTagGroupTagIdxMap[tagGroup.second.tagGroupId] = tagGroupIdx;
		tagGroupIdx++;
	}



}

const ShaderInfo RenderResourceManager::FAULT_SHADER_INFO = { 
	"Fault_Shader",
	PipeLineStage::FAULT,
};


const ShaderInfo& RenderResourceManager::GetShaderInfoResource(eastl::string tagId, PipeLineStage stage) const
{
	const auto& passIdx = m_materialTagIdRenderPassIdxMap.find(tagId);

	const auto& renderPassInfo = m_renderPassTable[passIdx->second];

	int stageIdx = static_cast<int>(stage);
	if (renderPassInfo.validList[stageIdx])
	{
		return m_shaderResourceTable[renderPassInfo.pipelines[stageIdx]];
	}
	else
	{
		//비활성 파이프의 정보 반환 비활성 반환용 객체를 만들어야함
		// => 해당 객체를 외부에서 받으면 경고를 발생시키거나 하는 방식으로 (비허용 상황) 
		return FAULT_SHADER_INFO;
	}

	
}

const ShaderInfo& RenderResourceManager::GetShaderInfoResource(uint32_t tagIdx, PipeLineStage stage) const
{
	const auto& renderPassInfo = m_renderPassTable[tagIdx];

	int stageIdx = static_cast<int>(stage);
	if (renderPassInfo.validList[stageIdx])
	{
		return m_shaderResourceTable[renderPassInfo.pipelines[stageIdx]];
	}
	else
	{
		return FAULT_SHADER_INFO;
	}
	
}

const PassInputLayoutContext& RenderResourceManager::GetTagPassLayoutResource(eastl::string tagId) const
{
	const auto& passIdx = m_materialTagIdRenderPassIdxMap.find(tagId);

	const auto& renderPassInfo = m_renderPassTable[passIdx->second];

	return renderPassInfo.m_passInputContext;
}

const PassInputLayoutContext& RenderResourceManager::GetTagPassLayoutResource(uint32_t tagIdx) const
{
	const auto& renderPassInfo = m_renderPassTable[tagIdx];
	return renderPassInfo.m_passInputContext;
}

const eastl::vector<uint32_t>& RenderResourceManager::GetMaterialTagIndices(eastl::string tagGroupId) const
{
	const auto& tagGroupIdx = m_materialTagGroupTagIdxMap.find(tagGroupId);
	const ResourceMaterialTagGroup& tagGroup = m_tagGroupTable[tagGroupIdx->second];
	return tagGroup.tagArray;
}
const eastl::vector<uint32_t>& RenderResourceManager::GetMaterialTagIndices(int tagGroupIdx) const
{
	const ResourceMaterialTagGroup& tagGroup = m_tagGroupTable[tagGroupIdx];
	return tagGroup.tagArray;
}
