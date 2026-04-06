//---------------------------------------------------------------------------

#ifndef uDataObjectH
#define uDataObjectH
//---------------------------------------------------------------------------
#include <IniFiles.hpp>
#include <SyncObjs.hpp>
//---------------------------------------------------------------------------
class TDataObject
{
	private :
		TCriticalSection* CSection;


	protected :
		TIniFile *mIniFile;

		String    mFileName;
		String    mPath;

		float  GetData(String Section, String Ident);
		String GetSData(String Section, String Ident);
		void   SetData(String Section, String Ident, float Value);
		void   SetSData(String Section, String Ident, String Value);


	public :
		__fastcall TDataObject(String path, String filename);
//		__fastcall TDataObject(String filename);
		__fastcall ~TDataObject();

		__property String FileName               = { read = mFileName };
		__property String Path                   = { read = mPath     };
		__property float  Value[String][String]  = { read = GetData  , write = SetData  };
		__property String SValue[String][String] = { read = GetSData , write = SetSData };


};
//---------------------------------------------------------------------------
#endif
