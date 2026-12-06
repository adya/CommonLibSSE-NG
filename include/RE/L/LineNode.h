#pragma once

#include "RE/B/BSIntrusiveRefCounted.h"
#include "RE/N/NiSmartPointer.h"
#include "RE/S/SimpleAnimationGraphManagerHolder.h"

namespace RE
{
	class NiAVObject;
	class StatsNode;

	class LineNode :
		public SimpleAnimationGraphManagerHolder,  // 00
		public BSIntrusiveRefCounted               // 18
	{
	public:
		inline static constexpr auto RTTI = RTTI_LineNode;
		inline static constexpr auto VTABLE = VTABLE_LineNode;

		~LineNode() override;  // 00

		// members
		NiPointer<NiAVObject> lineGeometry;  // 20
		StatsNode*            ownerStar;     // 28
		std::uint32_t         childIndex;    // 30
		std::uint32_t         pad34;         // 34
	};
	static_assert(sizeof(LineNode) == 0x38);
}
