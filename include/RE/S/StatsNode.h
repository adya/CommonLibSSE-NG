#pragma once

#include "RE/B/BSIntrusiveRefCounted.h"
#include "RE/B/BSTArray.h"
#include "RE/B/BSTEvent.h"
#include "RE/L/LineNode.h"
#include "RE/N/NiSmartPointer.h"
#include "RE/S/SimpleAnimationGraphManagerHolder.h"

namespace RE
{
	struct BSAnimationGraphEvent;
	class BSFadeNode;
	class NiAVObject;

	class StatsNode :
		public SimpleAnimationGraphManagerHolder,   // 00
		public BSIntrusiveRefCounted,               // 20
		public BSTEventSink<BSAnimationGraphEvent>  // 18
	{
	public:
		inline static constexpr auto RTTI = RTTI_StatsNode;
		inline static constexpr auto VTABLE = VTABLE_StatsNode;

		~StatsNode() override;  // 00

		// override (SimpleAnimationGraphManagerHolder)
		bool SetupAnimEventSinks(const BSTSmartPointer<BShkbAnimationGraph>& a_animGraph) override;  // 08
		void Unk_0C(void) override;                                                                  // 0C

		// override (BSTEventSink<BSAnimationGraphEvent>)
		BSEventNotifyControl ProcessEvent(const BSAnimationGraphEvent* a_event, BSTEventSource<BSAnimationGraphEvent>* a_eventSource) override;  // 01 - runs PlaySound on BSAnimationGraphEvent::optionalStr

		// members
		
		std::uint32_t unk24;  // 24 - not set by ctor; runtime state (selection/anim), purpose unconfirmed

		/// Outgoing perk lines: this star's outgoing perk-line beams.
		BSTArray<BSTSmartPointer<LineNode>> lines;  // 28

		/// Some sort of flag. For each perk StatsNode come in pairs, one with unk40=0 and one with unk40=1.
		///
		/// When set to 0, the StatsNode loads the perk-star mesh ("Interface/INTPerkStars01.nif") and it is the one visible in the constellation.
		/// When set to 1, the StatsNode has no mesh, and appears to be at a fixed offset from the visible node.
		std::uint32_t unk40;      // 40
		ActorValue    skill;      // 44 - owning skill AV. Filter key to isolate one tree in StatsMenu::unk2C0.
		std::uint32_t nodeIndex;  // 48 - BGSSkillPerkTreeNode::index this node maps to (variant 1 adds the skill AV as a disambiguator).
		std::uint32_t unk4C;      // 4C

		/// The star's scene node
		///
		/// Holds the world transform; perk-line geometry (LineNode::lineGeometry) is attached beneath it, and this node is attached to the per-tree "Point%02i" anchor under skydomeNode.
		NiPointer<BSFadeNode> positionNode50;  // 50
		NiPointer<NiAVObject> unk58;           // 58
		bool                  loaded3D;        // 60
	};
	static_assert(sizeof(StatsNode) == 0x68);
}
