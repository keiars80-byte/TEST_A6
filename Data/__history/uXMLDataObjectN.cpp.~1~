//---------------------------------------------------------------------------
#include <vcl.h>

#pragma hdrstop

#include "uXMLDataObjectN.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)

_XMLDataObjectN *XMLDataObjectN ;

_XMLDataObjectN::_XMLDataObjectN()
{
	CRSection = new TCriticalSection;
	Delimeter = '|';
	FirstNode = "AppData";
}

_XMLDataObjectN::~_XMLDataObjectN()
{
	delete CRSection;
}

bool _XMLDataObjectN::Open(AnsiString FileName)
{

	AnsiString Path = ExtractFilePath(Application->ExeName) + FileName;
	if (FileExists(Path) == false)
    {
		MessageDlg(Path + " File not found.", mtWarning, TMsgDlgButtons() << mbOK, 0);
		return false;

	}

	CRSection->Enter();
	try
	{
		xmlDoc.LoadFile(Path.c_str());
		XMLFileName = Path;
		return true;
	}
	__finally
	{
        CRSection->Release();
	}

	return false;
}

void _XMLDataObjectN::Save()
{
//    String Path = ExtractFilePath(Application->ExeName) + XMLFileName;
	AnsiString Path =  XMLFileName;
	if (FileExists(Path) == false)
    {
        return ;
	}
	CRSection->Enter();
	try
	{
		xmlDoc.SaveFile(Path.c_str()) ;
//		xmlDocument->SaveToFile(Path)   ;
	}
	__finally
	{
        CRSection->Release();
    }
}

void _XMLDataObjectN::Save(AnsiString filename)
{
    XMLFileName = filename;
	CRSection->Enter();
	try
	{
		xmlDoc.SaveFile(XMLFileName.c_str()) ;
//		xmlDocument->SaveToFile(XMLFileName)   ;
	}
	__finally
	{
        CRSection->Release();
    }
}

void _XMLDataObjectN::Lock()
{
	CRSection->Enter();
}

void _XMLDataObjectN::Release()
{
	CRSection->Release();
}

int _XMLDataObjectN::GetChildCount(AnsiString Path)
{
	CRSection->Enter();
	int Count = 0;
	try
	{
		TiXmlElement* pRoot;
		pRoot = GetNode(Path);

		if (pRoot == NULL) return 0;

		TiXmlElement* Child;

//		for( Child = pRoot->FirstChildElement("DATA");
		for( Child = pRoot->FirstChildElement();
				 Child;
				 Child = Child->NextSiblingElement()  )
		{
        	Count = Count + 1;
		}


	}
	__finally
	{
        CRSection->Release() ;
	}

	return Count;
}


// | 구분된 Path Node 를 찾는 함수
TiXmlElement* _XMLDataObjectN::GetNode(AnsiString Path)
{


	TStringList *lstPath ;
	CRSection->Enter();
	try
	{

		TiXmlElement* pRoot = xmlDoc.FirstChildElement(FirstNode.c_str());


		lstPath = new TStringList;

		lstPath->Delimiter = '|';
		lstPath->DelimitedText = Path;

		if (pRoot == NULL) return NULL;

		if (pRoot->NoChildren() == true)
		{
			return NULL;
		}

		for (int i = 0; i < lstPath->Count; i++)
		{
			AnsiString Name = Trim(lstPath->Strings[i]);
			pRoot	= pRoot->FirstChildElement(Name.c_str());

			if (pRoot == NULL)
			{
				lstPath->Clear();
				return NULL;
			}
		}

		return pRoot;
	}
	__finally
	{
		CRSection->Release();
		lstPath->Clear();
		delete lstPath;
	}

	return NULL;
}


AnsiString _XMLDataObjectN::GetAttribute(AnsiString Path, AnsiString Attr)
{
	CRSection->Enter();
	try
	{

		TiXmlElement* pRoot;
		pRoot = GetNode(Path);

		if (pRoot == NULL)
			return "" ;

		String retData = pRoot->Attribute(Attr.c_str());
		return retData;
	}
	__finally
	{
        CRSection->Release();
	}

	return "";
}

AnsiString _XMLDataObjectN::GetAttribute(AnsiString Path,AnsiString Name, AnsiString Attr)
{
	CRSection->Enter();
	try
	{

		TiXmlElement* pRoot;
		pRoot = GetNode(Path);

		if (pRoot == NULL)
			return "" ;

		TiXmlElement* pNode = FindNodeName(pRoot,Name);

		if (pNode == NULL)
		{
			return "";
        }


//		if( Path == "GLASS" && Name == "LOTID" && Attr == "Value")
//		{
//            int a = 0;
//        }
		AnsiString retData = pNode->Attribute(Attr.c_str());
		return retData;

	}
	__finally
	{
        CRSection->Release();
	}

	return "";
}

void _XMLDataObjectN::SetAttribute(AnsiString Path,AnsiString Attr, AnsiString Value)
{
	CRSection->Enter();
	try
	{

		TiXmlElement* pRoot;
		pRoot = GetNode(Path);

		if (pRoot == NULL)
			return  ;

		pRoot->SetAttribute(Attr.c_str(),Value.c_str());

	}
	__finally
	{
        CRSection->Release();
    }

}

void _XMLDataObjectN::SetAttribute(AnsiString Path,AnsiString Name,AnsiString Attr, AnsiString Value)
{
	CRSection->Enter();
	try
	{

		TiXmlElement* pRoot;
		pRoot = GetNode(Path);

		if (pRoot == NULL)
			return  ;

		TiXmlElement* pNode = FindNodeName(pRoot,Name);

		// Modify
		//if (pNode == NULL) return ;
		if(pNode == NULL)
		{
			pNode = AddItem(Path,"DATA");
			pNode->SetAttribute("Name", Name.c_str() );
		}
		pNode->SetAttribute(Attr.c_str(),Value.c_str());

	}
	__finally
	{
        CRSection->Release();
	}
}

//void _XMLDataObjectN::AddItem(AnsiString Path,AnsiString newChildName)
//{
//	CRSection->Enter();
//	try
//	{
//
//		TiXmlElement* pRoot;
//		pRoot = GetNode(Path);
//
//		if (pRoot == NULL) return ;
//
//		 해당 Node가 없을 경우 추가  2013-04-22 JHCho
//		TiXmlElement *tmpNode = pRoot->FirstChildElement(newChildName.c_str());
//		if (tmpNode == NULL)
//		{
//			TiXmlElement item(newChildName.c_str() );
//			pRoot->InsertEndChild(item);
//		}
//	}
//	__finally
//	{
//		CRSection->Release();
//	}
//}


TiXmlElement* _XMLDataObjectN::AddItem(AnsiString Path,AnsiString newChildName)
{
	CRSection->Enter();
	try
	{

		TiXmlElement* pRoot;
		pRoot = GetNode(Path);

		if (pRoot == NULL) return NULL;

		TiXmlElement item(newChildName.c_str() );
		TiXmlNode *Node = pRoot->InsertEndChild(item);
		return  Node->ToElement() ;

	}
	__finally
	{
		CRSection->Release();
	}
	return NULL;
}

void _XMLDataObjectN::AddItem(AnsiString Path,AnsiString newChildName,AnsiString Value)
{

	AddItem(Path,newChildName);
	Path += "|" + newChildName;
	SetAttribute(Path,"VALUE",Value);
}

void _XMLDataObjectN::DeleteItem(AnsiString Path)
{
	CRSection->Enter();
	try
	{

		TiXmlElement* pRoot;
		pRoot = GetNode(Path);

		if (pRoot == NULL) return ;

		pRoot-> Clear() ;
	}
	__finally
	{
        CRSection->Release();
	}
}

void _XMLDataObjectN::DeleteItem(AnsiString Path,AnsiString Name)
{
	CRSection->Enter();
	try
	{
 		TiXmlElement* pRoot;
		pRoot = GetNode(Path);

		if (pRoot == NULL) return ;

		TiXmlNode *Node =  pRoot->FirstChild() ;
		while(Node != NULL)
		{
			TiXmlNode *tmp = Node;
			Node = Node->NextSibling();
			if (tmp->Value()  == Name)
			{
				pRoot->RemoveChild(tmp);
			}
		}
	}
	__finally
	{
		CRSection->Release();
	}
}

void _XMLDataObjectN::CopyItem(AnsiString Src,AnsiString Dest)
{
	CRSection->Enter();
	try
	{

		TiXmlElement* pSrc  = GetNode(Src);;
		TiXmlElement* pDest = GetNode(Dest);;

		if (pSrc == NULL) return ;
		if (pDest == NULL) return ;

//		TiXmlNode *SrcNode =  pSrc ->FirstChild();
//		TiXmlNode *DestNode = pDest ->Parent() ;

//		pDest->InsertEndChild()
		pDest->InsertEndChild(*pSrc) ;

	}
	__finally
	{
		CRSection->Release();
	}
}

AnsiString _XMLDataObjectN::ChildList(AnsiString Path)
{
	CRSection->Enter();

	String tmpString;

	try
	{
//		int Count = 0;

		TiXmlElement* pRoot;
		pRoot = GetNode(Path);

		if (pRoot == NULL) return "";

		TiXmlElement* Child;

		for( Child = pRoot->FirstChildElement();
				 Child;
				 Child = Child->NextSiblingElement()  )
		{
			String tmpName = Child->Value();
			if (tmpString != "" )
			{
				tmpString += ",";
			}
			tmpString += tmpName;

		}

		return tmpString;
	}
	__finally
	{
		CRSection->Release();
	}

	return   "" ;
}

void _XMLDataObjectN::SetDataValue( AnsiString Name, AnsiString Attr, AnsiString Value)
{
	SetAttribute(DefaultPath , Name, Attr, Value);
}

AnsiString _XMLDataObjectN::GetDataValue(AnsiString Name, AnsiString Attr)
{
	return GetAttribute(DefaultPath , Name, Attr);
}


TiXmlElement*  _XMLDataObjectN::FindNodeName(TiXmlElement *pNode, String Name)
{

	TiXmlElement* Child;

	for( Child = pNode->FirstChildElement();
			 Child;
			 Child = Child->NextSiblingElement()  )
	{
		String tName = Child->Attribute("Name");
		if (tName == Name)
		{
			return Child;

		}
	}

	return NULL;
}

String _XMLDataObjectN::FileName()
{
	return XMLFileName;
}

