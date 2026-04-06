//---------------------------------------------------------------------------

#ifndef uLinearH
#define uLinearH
//---------------------------------------------------------------------------

struct _LinearData
{
    String  Name;
    int     AxisNo;
    float   CstToMicro ;
    float   MaxV;
	float   AccTime;
};
//---------------------------------------------------------------------------

class TLinear
{
private :
	int ID;
	TThreadList* LstLinear;
	bool FOpened;


private :
	void Clear();

    bool    GetAmpFault(String Name)      ;
	bool    GetFollowingError(String Name);
    float   GetReadlp(String Name)       ;
	bool    GetIsMoving(String Name);
    float   GetSpeed(String Name);
	void    SetSpeed(String Name, float speed);

    float   GetAccTime(String Name);
	void    SetAccTime(String Name, float time);

    bool IsRunning(int nCoordinate);
    String ReadlpAngle(int Index)  ;
    String ReadlpFormat(int Index) ;

    void swNLimit(int Index, float pos);
    void swPLimit(int Index, float pos);



    String retStrMove(int Index, float pos);
    String retStrCMoveP(int Index);
	String retStrCMoveN(int Index);


public :
	__fastcall TLinear();
	__fastcall ~TLinear();


	void LoadData();
	bool Open();
	void Close();

	void CMoveP(String Name);
    void CMoveN(String Name);
    void Stop(String Name);


    bool IsHome(String Name);
	String Command(String Cmd);


    void Move(String Name, float pos);

	bool OpenLoop(String Name);

	float CtsToUM(String Name, float cts);
	float UMToCts(String Name, float um);
	bool  Exist(String Name);
	float GetMaxV(String Name);
	_LinearData* FindLinear(String Name);
	bool    IsMovingAll();

	void GetLinearList(TStringList* motorlist);

    __property float Readlp[String Name]            = { read = GetReadlp                           };
    __property float AmpFault[String Name]          = { read = GetAmpFault                         };
    __property float FollowingError[String Name]    = { read = GetFollowingError                   };
    __property float IsMoving[String Name]          = { read = GetIsMoving                         };
	__property float Speed[String Name]             = { read = GetSpeed,     write = SetSpeed      };
	__property float AccTime[String Name]           = { read = GetAccTime,   write = SetAccTime    };

	__property bool  Opened = { read= FOpened };


};
//---------------------------------------------------------------------------
extern TLinear* Linear;
//---------------------------------------------------------------------------
#endif
