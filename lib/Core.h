#pragma once
#define DLLIMPORT __declspec(dllimport)
#define OVERRIDE override

namespace SeriousEngine
{
	// Put Static Function and Class Declarations Here
	DLLIMPORT void conLogF(char*, ...);
	DLLIMPORT void* memNewRC_internal(long, class CDataType*);


// Example of trying to declare classes here
// It's possible but it can get incredibly ugly depending on what you need
// to do with them

// Example is built from flashintv's Sam2_DirectConnections repo
/*
class CDataType;

class CObject
{
public:
	virtual ~CObject();
	virtual CDataType* mdGetDataType();
};

class CSmartObject : public CObject
{
public:
	virtual ~CSmartObject() OVERRIDE;
	virtual CDataType* mdGetDataType() OVERRIDE;
	virtual void DeleteSelf();
	virtual CSmartObject* AcquireReplacement();
	virtual void InitiateDelayedLoad();
	virtual int IsReplacementReady();

	// Pure Padding to make sure CModuleBeacon is of size 0x30
	// I kinda hate it lmao
	int field_04;
	int field_08;
};

class CResource : public CSmartObject
{
public:
	virtual ~CResource() OVERRIDE;
	virtual CDataType* mdGetDataType() OVERRIDE;
	virtual void DeleteSelf() OVERRIDE;
	virtual CSmartObject* AcquireReplacement() OVERRIDE;
	virtual int IsReplacementReady() OVERRIDE;
	virtual class CString GetSimpleInfo();
	virtual class CStockDumpInfo GetSimpleInfoCSV();
	virtual void GetShellOpenPaths( class CString&, class CString& );
	virtual void Finalize( enum EPlatform, char const* );

	// Pure Padding to make sure CModuleBeacon is of size 0x30
	// I kinda hate it lmao
	int field_0c;
	int field_10;
	int field_14;
	int field_18;
	int field_1c;
	int field_20;
	int field_24;
	int field_28;
	int field_2c;
};

class CModuleBeacon : public CResource {
public:
	virtual ~CModuleBeacon();
	virtual CDataType* mdGetDataType();
};
*/
}