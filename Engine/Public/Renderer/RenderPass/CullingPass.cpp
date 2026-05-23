#include <Renderer/RenderPass/CullingPass.h>

#include <Renderer/GlobalRenderer.h>
#include <Renderer/MeshDrawCommand.h>

#include <RHI/RHIDescriptions.h>
#include <RHI/RHIResources.h>
#include <RHI/RHICommandList.h>

namespace wtr
{
	CullingPass::CullingPass()
		: ComputePass(64,64,64)
	{
	}

	eResourceState CullingPass::GetResourceState() const
	{
		return eResourceState::eReady;
	}

	void CullingPass::Upload(Memory::RefPtr<RHICommandList> cmdList)
	{
		return;
	}

	bool CullingPass::Draw(const MeshDrawCommands& drawCommands, const LightProxies& lightProxies, Memory::RefPtr<RHICommandList> cmdList)
	{
		if (!cmdList)
		{
			return false;
		}

		if (drawCommands.Empty())
		{
			return true;
		}

		return true;
	}

	bool CullingPass::SetCommand(Memory::RefPtr<RHICommandList> cmdList, Memory::RefPtr<const RHIPipeLine> pipeline, Memory::RefPtr<const MeshDrawCommand> drawCommand)
	{
		if (!cmdList || !pipeline || !drawCommand)
		{
			return false;
		}

		const RHIResourceBinding camera = pipeline->GetBindingSlot(eResourceSlot::eCamera);
		const RHIResourceBinding indirect = pipeline->GetBindingSlot(eResourceSlot::eIndirect);
		const RHIResourceBinding visible = pipeline->GetBindingSlot(eResourceSlot::eVisible);
		const RHIResourceBinding transform = pipeline->GetBindingSlot(eResourceSlot::eTransform);
		const RHIResourceBinding localBouding = pipeline->GetBindingSlot(eResourceSlot::eLocalBounding);

		if (camera.location == 0 || indirect.location == 0 || visible.location == 0 || transform.location == 0 || localBouding.location == 0)
		{
			return false;
		}

		const auto cameraBuffer = GlobalResource::GetCamera();
		const auto indirectBuffer = drawCommand->indirect;
		const auto visibleBuffer = drawCommand->visible;
		const auto transformBuffer = drawCommand->transform;
		const auto boudingBoxBuffer = drawCommand->localBounding;
		if (!cameraBuffer || cameraBuffer->GetState() != eResourceState::eReady ||
			!indirectBuffer || indirectBuffer->GetState() != eResourceState::eReady ||
			!visibleBuffer || visibleBuffer->GetState() != eResourceState::eReady ||
			!transformBuffer || transformBuffer->GetState() != eResourceState::eReady ||
			!boudingBoxBuffer || boudingBoxBuffer->GetState() != eResourceState::eReady)
		{
			return false;
		}

		cmdList->SetBuffer(cameraBuffer, camera.location);
		cmdList->SetBuffer(indirectBuffer, indirect.location);
		cmdList->SetBuffer(visibleBuffer, visible.location);
		cmdList->SetBuffer(transformBuffer, transform.location);
		cmdList->SetBuffer(boudingBoxBuffer, localBouding.location);

		return true;
	}

	void CullingPass::UnsetCommand(Memory::RefPtr<RHICommandList> cmdList)
	{
		if (!cmdList)
		{
			return;
		}
	}
}