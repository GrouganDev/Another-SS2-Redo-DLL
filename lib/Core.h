#pragma once
#define DLLIMPORT __declspec(dllimport)
#define OVERRIDE override

namespace SeriousEngine
{
	// Put Static Function and Class Declarations Here
	DLLIMPORT void conLogF(char*, ...);
	DLLIMPORT void* memNewRC_internal(long, class CDataType*);
	DLLIMPORT char const* strTranslate(const char*);


// Example of trying to declare classes here
// It's possible but it can get incredibly ugly depending on what you need
// to do with them

// Example is built from flashintv's Sam2_DirectConnections repo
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
	int unknown_padding[2];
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
	int unknown_padding[9];
};

class CModuleBeacon : public CResource {
public:
	virtual ~CModuleBeacon();
	virtual CDataType* mdGetDataType();
};

class CResourceFile {
public:
	virtual ~CResourceFile();
	virtual void Finalize_t(class CResourceFile*, enum EPlatform, char*);
	virtual class CSmartObject* AcquireReplacement();
	virtual CDataType* mdGetDataType();

	void RegisterModuleResource(long, const char*, CResource*);

	int unknown_padding[17];
};

class CString {
public:
	CString();
	explicit CString(long);
	explicit CString(const char*);
	CString(char, long);
	CString(const char*, long);
	CString(const CString&);
};
}