#pragma once
#include "Engine.h"

namespace SeriousEngine
{
	enum WeaponFlags;
	enum PowerUpIndex;
	// Put Static Function and Class Declarations Here
	DLLIMPORT WeaponFlags samGetDefaultDoubleWeaponFlags();

class CAutoShotgunItemEntity;
class CUziItemEntity;
class CPlayerPuppetEntity;


/*
template <typename T>
class Handle;

class CBaseEntity : public CEntity {
	virtual ~CBaseEntity();
	virtual CDataType* mdGetDataType();
	virtual void mdPostCopy() OVERRIDE;
	virtual void mdPostRead() OVERRIDE;
	virtual CString* mdGetName() OVERRIDE;
	virtual void OnCreate(class CEntityProperties);
	virtual void OnNetCreate(CEntityProperties);
	virtual void OnUpdate(CEntityProperties);
	virtual void OnDelete();
	//CEntity's OnJointUnlinked()
	//CEntity's OnJointOverload()

	virtual void AddDebugEntities(class CEntityArray*);
	virtual void AdjustBaseline(CEntity*, long);
	virtual void BeDestroyedByPeircingProjectile();
	virtual int CanBeKicked();
	virtual int CanBePickedAsTool();
	virtual void ClearNextThink() OVERRIDE;
	virtual void CollectForSortedIteration() OVERRIDE;
	virtual void DoJump(class Vector3f, float, float, float, int);
	virtual int GetAbsPlacement() OVERRIDE;
	virtual void GetAngVelocity();
	virtual int GetAttacmentAbsolutePlacement(class IDENT,class Matrix34f &);
	virtual int GetAttacmentRelativePlacement(IDENT,class Matrix34f &);
	virtual Box3f GetBoundingBox() OVERRIDE;
	virtual Box3f GetBoundingBoxForAutoAiming();
	virtual unsigned long GetHealthColor();
	virtual float GetMass();
	virtual CString* GetObjectManipulationMessage();
	virtual long GetPiercingProjectileResilience();
	virtual Vector3f GetThreatSoundOrigin();
	virtual class CCharacterTool* GetTool();
	virtual float* GetToolAbsPlacement();
	virtual Matrix34f GetToolRelPlacement();
	virtual float GetUpdatePriority();
	virtual Vector3f GetVelocity();
	virtual class QuatVect GetViewOrigin(class LOSRequestPurpose);
	virtual Vector3f GetViewTarget(LOSRequestPurpose);
	virtual int InflictDamage_EDT(long);




	virtual void OnFluidTouched();
	virtual int OnHullTouched(Handle<class CHull>,
		Handle<CHull>,class CMaterialAttributes *,
		CMaterialAttributes *, Vector3f,Vector3f,float);

	virtual void OnSimStart();
	virtual void OnSpawn();
	virtual void OnStep();

	virtual void ReceiveForceImpulse(class CBody, Vector3f, Vector3f);
	virtual void RenderRanges();
	virtual void SetAbsPlacement() OVERRIDE;
	virtual void SetLookTarget(Handle<CBaseEntity>);
	virtual void SetNextThink(float, IDENT) OVERRIDE;
	virtual int Teleport(QuatVect);
};


class CBaseItemEntity
{
public:
	virtual ~CBaseItemEntity();
	virtual void mdPostCopy();
	virtual void mdPostRead();
	virtual class CString mdGetName();
	virtual int OnHullTouched();
	virtual void SetAbsPlacement();
	virtual int GetAbsPlacement();
	virtual void CollectForSortedIteration();
	virtual void SetNextThink(int, int);
	virtual void ClearNextThink();
	virtual float GetRelevantDistance();
	virtual void GetBoundingBox();

	int unknown_padding[7];
};

class CHandGrenadesItemEntity {
public:
	virtual ~CHandGrenadesItemEntity();
	virtual long GetPickupAmount();
};
*/
}