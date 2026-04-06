//---------------------------------------------------------------------------

#ifndef uIOListH
#define uIOListH
//---------------------------------------------------------------------------

enum _IOType {iotUnknown = -1 , iotIN = 1, iotOUT = 2} ;
enum _IOOnOff {ioOn = 1, ioOff = 0 } ;
enum _IOBoardType {iob16In = 0, iob16Out = 1, iob8In8Out = 2 };

/**
 @class  _IOData
 @brief  각 IO Bit 에 대한 정보 구조체
**/

struct _IOData
{
	/// X010 등 전장팀에서 관리하는 번호 표시
	String  Label;
	/// Name 거의 모든 처리가 Name 을 기준으로 이뤄진다.
	String  Name;
    /// 몇번째 Bit
	int     BitNo;
	/// Normal On, Normal Off Type 정보
	String  OnType;

	_IOOnOff OnOff;
} ;
//---------------------------------------------------------------------------

class _IOList
{
private :
	TThreadList* LstIO;
	bool         FIOReset;


private :
	void ClearIOData();

	_IOData* FindIO(String IOName);


public :
	__fastcall _IOList();
	__fastcall ~_IOList();

	void LoadData();

	void Open(bool IOReset);
	void Close();

	_IOOnOff GetOnOff(String IOName);
	void     SetOnOff(String IOName, _IOOnOff OnOff);
	bool     GetIOExist(String IOName);

	void GetIOList(TStringList* lst);


	__property bool IOReset    = { write = FIOReset    };


};
//---------------------------------------------------------------------------
extern _IOList* IOList;
#endif
