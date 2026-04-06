//---------------------------------------------------------------------------

#ifndef uXMLDataObjectNH
#define uXMLDataObjectNH
//---------------------------------------------------------------------------

#include <SyncObjs.hpp>
#include "tinyxml.h"

class _XMLDataObjectN
{

protected:
	AnsiString              XMLFileName;
//    String              DefaultPath;
	TCriticalSection    *CRSection;
	TiXmlDocument 		xmlDoc;
	char				Delimeter;
	AnsiString			FirstNode;

private :
//	void  SetDataValue (String Name , String Attr ,  String Value);
//	String GetDataValue(String Name , String Attr );

protected :
//	TiXmlElement* GetNode(String Path);
//    _di_IXMLNode GetNode(_di_IXMLNode node, String AttrName, String AttrValue);

public :
	_XMLDataObjectN();
	~_XMLDataObjectN();

	virtual bool Open(AnsiString FileName);
	virtual void Close(){};

	void Save();
	void Save(AnsiString filename);
	void Lock();
	void Release();

	TiXmlElement* GetNode(AnsiString Path);

	AnsiString GetAttribute(AnsiString Path,  AnsiString Attr);
	AnsiString GetAttribute(AnsiString Path, AnsiString Name, AnsiString Attr);

	void SetAttribute(AnsiString Path,  AnsiString Attr, AnsiString Value);
	void SetAttribute(AnsiString Path,AnsiString Name,  AnsiString Attr, AnsiString Value);

	int GetChildCount(AnsiString Path);
//	void AddItem(AnsiString Path,AnsiString newChildName);
	void AddItem(AnsiString Path,AnsiString newChildName,AnsiString Value);

	TiXmlElement* AddItem(AnsiString Path,AnsiString newChildName);

	void DeleteItem(AnsiString Path);
	void DeleteItem(AnsiString Path,AnsiString Name);
	void CopyItem(AnsiString Src,AnsiString Dest);


	AnsiString ChildList(AnsiString Path);

	TiXmlElement* FindNodeName(TiXmlElement *pNode, String Name);

//	String FileName();
//
//	void Save();
//	void Save(String filename);
//	String ChildList(String Path);
//
//
//	bool GetAttrBool(String Path, String Name, String Attr);
//	float GetAttrFloat(String Path, String Name, String Attr);
//	int GetAttrInt(String Path, String Name, String Attr);
//
//	void SetAttrBool(String Path, String Name, String Attr, bool truefalse );
//
//
//
//	void DeleteChild(String Path);
//	void AddChild(String Path,String newChildName);
//	void DeleteNode(String Path);


private :


protected :
	AnsiString  DefaultPath ;
	void  SetDataValue (AnsiString Name , AnsiString Attr ,  AnsiString Value);
	AnsiString GetDataValue(AnsiString Name , AnsiString Attr );

public :
//    __property String   SetDefaultPath   = {write = DefaultPath            , read = DefaultPath    };

    String FileName();

	__property AnsiString   SetDefaultPath   = {write = DefaultPath
		, read = DefaultPath    };
	__property AnsiString   Value[AnsiString Name][AnsiString Attr]
		= {write = SetDataValue            , read = GetDataValue    };

};

extern _XMLDataObjectN *XMLDataObjectN ;

#endif
