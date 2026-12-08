#pragma once
#include "Core.h"

namespace SeriousEngine
{
	// Put Static Function and Class Declarations Here
class CEntity
{
public:
	virtual ~CEntity();
	virtual void mdPostCopy();
	virtual void mdPostRead();
	virtual CString* mdGetName();
	virtual int OnHullTouched();
	virtual void SetAbsPlacement();
	virtual int GetAbsPlacement();
	virtual void CollectForSortedIteration();
	virtual void SetNextThink(float, class IDENT);
	virtual void ClearNextThink();
	virtual float GetRelevantDistance();
	virtual class Box3f GetBoundingBox();

	int unknown_padding[7];
};


}