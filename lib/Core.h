#pragma once
#define DLLIMPORT __declspec(dllimport)
#define OVERRIDE override

namespace SeriousEngine
{
	// Put Static Function and Class Declarations Here
	DLLIMPORT void conLogF(char*, ...);
	DLLIMPORT void* memNewRC_internal(long, class CDataType*);
}