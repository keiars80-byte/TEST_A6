//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

// Kevin Simulation Mode   :  장비 프로그램 시뮬레이션을 위해 H/W 동작 부분을 가상으로 구현하여 정보를 관리하기위한 파일
#include "uHWEngineSimul.h"
#include "uHWCommon.h"
#include <memory>
#include "uHWEngineObject.h"

class TthrHWSimul : TThread
{
private:
	void __fastcall Execute()
	{
		while(Terminated == false)
		{
			if( HWEngineSimul != NULL )
			{
//				Synchronize(&HWEngineSimul->MotorMovingScenario);
			}
			::SleepEx(20, false);
		}
	}
public:
	__fastcall TthrHWSimul(bool CreateSuspended)
	{
		CoInitialize(NULL);
	}
	__fastcall ~TthrHWSimul()
	{
		Terminate();
		CoUninitialize();
	}
};
TthrHWSimul* thrHWSimul;

//---------------------------------------------------------------------------
#pragma package(smart_init)

_HWEngineSimul* HWEngineSimul;

__fastcall _HWEngineSimul::_HWEngineSimul()
{
	IO    = new TThreadList;
	MOTOR = new TThreadList;

	LoadData();

	JobDataList->Add("MotorMovingScenario", jbl0, &MotorMovingScenario);
	JobDataList->Start("MotorMovingScenario");
//	thrHWSimul = new TthrHWSimul(false);
}
//---------------------------------------------------------------------------

__fastcall _HWEngineSimul::~_HWEngineSimul()
{
	if( thrHWSimul ) delete thrHWSimul;

	S_SIMUL_IO* tmpIO;
	TList* List = IO->LockList();
	try
	{
		for( int i = 0; i < List->Count; i++ )
		{
			tmpIO = (S_SIMUL_IO*)List->Items[i];
			delete tmpIO;
		}
	}
	__finally
	{
		IO->UnlockList();
		IO->Clear();
		delete IO;
	}

	S_SIMUL_MOTOR* tmpMotor;
	TList* List1 = MOTOR->LockList();
	try
	{
		for( int i = 0; i < List1->Count; i++ )
		{
			tmpMotor = (S_SIMUL_MOTOR*)List1->Items[i];
			delete tmpMotor;
		}
	}
	__finally
	{
		MOTOR->UnlockList();
		MOTOR->Clear();
		delete MOTOR;
	}
}
//---------------------------------------------------------------------------

void _HWEngineSimul::LoadData()
{
	std::auto_ptr <TStringList > stList(new TStringList);
	TStringList *SubList = new TStringList;
//	std::auto_ptr <TStringList > SubList(new TStringList);

	SubList->StrictDelimiter = true;
	SubList->Delimiter = ',';

	TStringList* tmpIOList = new TStringList;
//	std::auto_ptr <TStringList > tmpIOList(new TStringList);
	IOList->GetIOList(tmpIOList);
	for( int i = 0; i < tmpIOList->Count; i++ )
	{
		S_SIMUL_IO* tmpIO = new S_SIMUL_IO;
		SubList->DelimitedText = tmpIOList->Strings[i];

		//cglim 20221008
		if (SubList->Count < 2)
			continue;

		tmpIO->Label = SubList->Strings[0];
		tmpIO->Name  = Trim(SubList->Strings[1]);
		tmpIO->OnOff = ioOff;
		IO->Add(tmpIO);
	}
	delete tmpIOList;

	TStringList* tmpMotorList = new TStringList;
//	std::auto_ptr <TStringList > tmpMotorList(new TStringList);
	if( HWCommon->KindOfMotor == "MC8020" ) //cglim 20220829
	{
		MotorMC8020->GetMotorList(tmpMotorList);
	}
	else
	{
		Motor->GetMotorList(tmpMotorList);
	}

	String Path = ExtractFilePath(Application->ExeName) + "Setup.ini";

	std::unique_ptr<TIniFile>IniFile(new TIniFile(Path));

	CK3MEnable = IniFile->ReadBool("SYSTEM", "CK3M", false);
	UMACEnable = IniFile->ReadBool("SYSTEM", "UMAC", false);

	if (CK3MEnable) CK3M->GetLinearList(tmpMotorList);
	if (UMACEnable) Linear->GetLinearList(tmpMotorList);

	for( int i = 0; i < tmpMotorList->Count; i++ )
	{
		S_SIMUL_MOTOR* tmpMotor = new S_SIMUL_MOTOR;
		tmpMotor->Name = tmpMotorList->Strings[i];
		tmpMotor->HomeSeq = 0;
		tmpMotor->HomeState = homNone;
		tmpMotor->IsMoving = false;
		tmpMotor->V = 0;
		tmpMotor->LP = 0;
		tmpMotor->LimitN = false;
		tmpMotor->LimitP = false;
		tmpMotor->EdgeSetTime = GetCurrentTime();
		for( int j = 0; j < 4; j++ )
		{
			tmpMotor->GetEdge[j] = false;
			tmpMotor->SetEdge[j] = false;
		}
		MOTOR->Add(tmpMotor);
	}
	delete tmpMotorList;
//	delete SubList;
}
//---------------------------------------------------------------------------

S_SIMUL_IO* _HWEngineSimul::FindIO(String Name)
{
	TList* List = IO->LockList();

	S_SIMUL_IO* tmp = NULL;

	try
	{
		for( int i = 0; i < List->Count; i++ )
		{
			 tmp = (S_SIMUL_IO*)List->Items[i];

			 if( tmp->Name == Name )
			 {
				return tmp;
			 }
			 else if( tmp->Label == Name )
			 {
				return tmp;
			 }
		}
	}
	__finally
	{
		IO->UnlockList();
		List = NULL;
		delete List;
	}

	return NULL;
}
//---------------------------------------------------------------------------

S_SIMUL_MOTOR* _HWEngineSimul::FindMotor(String Name)
{
	TList* List = MOTOR->LockList();

	S_SIMUL_MOTOR* tmp = NULL;

	try
	{
		for( int i = 0; i < List->Count; i++ )
		{
			 tmp = (S_SIMUL_MOTOR*)List->Items[i];

			 if( tmp->Name == Name )
			 {
				 return tmp;
             }
		}
	}
	__finally
	{
		MOTOR->UnlockList();
	}

	return NULL;
}
//---------------------------------------------------------------------------

_IOOnOff _HWEngineSimul::GetOnOff(String Name)
{
	S_SIMUL_IO* tmp;
	_IOOnOff    OnOff = ioOff;

	tmp = FindIO(Name);
	OnOff = tmp->OnOff;
	return OnOff;
}
//---------------------------------------------------------------------------

void _HWEngineSimul::SetOnOff(String Name, _IOOnOff OnOff)
{
	S_SIMUL_IO* tmp;

	tmp = FindIO(Name);
	tmp->OnOff = OnOff;
}
//---------------------------------------------------------------------------

float _HWEngineSimul::GetLP(String Name)
{
	S_SIMUL_MOTOR* tmp = NULL;
	float Pos = 0.0;

	tmp = FindMotor(Name);
	if( tmp == NULL ) return 0.0;
	Pos = tmp->LP;
	return Pos;
}
//---------------------------------------------------------------------------

void _HWEngineSimul::SetSpeed(String Name, float Speed)
{
	S_SIMUL_MOTOR* tmp = NULL;

	tmp = FindMotor(Name);
	if( tmp == NULL ) return;
	tmp->V = Speed;
}
//---------------------------------------------------------------------------

void _HWEngineSimul::SetMove(String Name, float Pos)
{
	S_SIMUL_MOTOR* tmp = NULL;

	tmp = FindMotor(Name);
	if( tmp == NULL ) return;

	tmp->MovingSeq = 0;
	tmp->MovingStartTime = GetCurrentTime();
	tmp->IsMoving = true;

	// Edge Simultation 수정 : 가려는 위치가 현재 값보다 작으면 Negative 쪽으로 움직이므로 Edge 해제
	if( tmp->LP > Pos )
	{
		for( int i = 0; i < 4; i++ )
		{
			tmp->SetEdge[i] = false;
			tmp->GetEdge[i] = false;
        }
    }

	// Kevin 2014.11.21 : Fast Simulation
	if( HWCommon->FastSimulation )
	{
		tmp->LP = Pos;
		if( tmp->LP > 0 ) tmp->LimitN = false;
		else
		{
			tmp->LimitN = true;
		}
	}

	tmp->StartP  = tmp->LP;
	tmp->TargetP = Pos;
}
//---------------------------------------------------------------------------

bool _HWEngineSimul::GetIsMoving(String Name)
{
	S_SIMUL_MOTOR* tmp = NULL;
	bool ret = false;

	tmp = FindMotor(Name);
	if( tmp == NULL ) return ret;
	ret = tmp->IsMoving;
	return ret;
}
//---------------------------------------------------------------------------

void _HWEngineSimul::SetStop(String Name, bool OnOff)
{
	if( OnOff == false ) return;

	S_SIMUL_MOTOR* tmp = NULL;

	tmp = FindMotor(Name);
	if( tmp == NULL ) return;

	tmp->IsMoving = false;
}
//---------------------------------------------------------------------------

void _HWEngineSimul::SetLimitN(String Name, bool OnOff)
{
	S_SIMUL_MOTOR* tmp = NULL;

	tmp = FindMotor(Name);
	if( tmp == NULL ) return;
	tmp->LimitN = OnOff;
	if( OnOff == true ) tmp->LimitP = !OnOff;
}
//---------------------------------------------------------------------------

bool _HWEngineSimul::GetLimitN(String Name)
{
	S_SIMUL_MOTOR* tmp = NULL;
	bool OnOff = false;

	tmp = FindMotor(Name);
	if( tmp == NULL ) return OnOff;
	OnOff = tmp->LimitN;
	return OnOff;
}
//---------------------------------------------------------------------------

void _HWEngineSimul::SetLimitP(String Name, bool OnOff)
{
	S_SIMUL_MOTOR* tmp = NULL;

	tmp = FindMotor(Name);
	if( tmp == NULL ) return;
	tmp->LimitP = OnOff;
	if( OnOff == true ) tmp->LimitN = !OnOff;
}
//---------------------------------------------------------------------------

bool _HWEngineSimul::GetLimitP(String Name)
{
	S_SIMUL_MOTOR* tmp = NULL;
	bool OnOff = false;

	tmp = FindMotor(Name);
	if( tmp == NULL ) return OnOff;
	OnOff = tmp->LimitP;
	return OnOff;
}
//---------------------------------------------------------------------------

void _HWEngineSimul::SetEdgeOpen(String Name, int IONo, bool OnOff)
{
	S_SIMUL_MOTOR* tmp = NULL;

	tmp = FindMotor(Name);
	tmp->SetEdge[IONo-1] = OnOff;
	tmp->EdgeSetTime = GetCurrentTime();
}
//---------------------------------------------------------------------------

bool _HWEngineSimul::GetEdgeOpen(String Name, int IONo)
{
	S_SIMUL_MOTOR* tmp = NULL;
	bool OnOff = false;

	tmp = FindMotor(Name);
	if( tmp == NULL ) return OnOff;
	OnOff = tmp->GetEdge[IONo-1];
    return OnOff;
}
//---------------------------------------------------------------------------

bool _HWEngineSimul::GetIsHome(String Name)
{
	S_SIMUL_MOTOR* tmp = NULL;
	bool OnOff = false;

	tmp = FindMotor(Name);
	if( tmp == NULL ) return OnOff;
	if( tmp->HomeState == homEnd )
	{
		OnOff = true;
	}
	return OnOff;
}
//---------------------------------------------------------------------------

void _HWEngineSimul::SetStartHome(String Name, bool OnOff)
{
	S_SIMUL_MOTOR* tmp = NULL;

	tmp = FindMotor(Name);
	if( tmp == NULL ) return;

	if( OnOff == true )
	{
		tmp->HomeState = homIng;
		tmp->HomeSeq = 0;
		tmp->TargetP = 0;

		for( int i = 0; i < 4; i++ )
		{
			tmp->GetEdge[i] = false;
			tmp->SetEdge[i] = false;
		}
	}
	else
	{
		tmp->HomeState = homNone;
	}
}
//---------------------------------------------------------------------------

void _HWEngineSimul::HomeSequence()
{
	S_SIMUL_MOTOR* tmp = NULL;

	TList* List = MOTOR->LockList();

	try
	{
		for( int i = 0; i < List->Count; i++ )
		{
			tmp = (S_SIMUL_MOTOR*)List->Items[i];

			if( tmp->HomeState == homIng ) HomeSearch(tmp->Name);
        }
	}
	__finally
	{
		MOTOR->UnlockList();
	}
}
//---------------------------------------------------------------------------

void _HWEngineSimul::HomeSearch(String Name)
{
	S_SIMUL_MOTOR* tmp = NULL;

	tmp = FindMotor(Name);
	if( tmp == NULL ) return;

	switch( tmp->HomeSeq )
	{
		case 0 :
		{
			TMotorMcx314Parameter* tmpM;
			if( HWCommon->KindOfMotor == "MC8020" ) //cglim 20220829
			{
				tmpM = MotorMC8020->FindMotor(Name);
			}
			else
			{
				tmpM = Motor->FindMotor(Name);
			}

			tmp->HomeState = homIng;
			tmp->LimitN = false;
			tmp->LimitP = false;
			tmp->V = tmpM->PreHomeV;
			tmp->HomeSeq++;
		}
		break;

		case 1 :
			SetMove(tmp->Name,0);
			tmp->HomeSeq++;
		break;

		case 2 :
			if( GetIsMoving(tmp->Name) == true ) break;
			tmp->HomeSeq++;
		break;

		case 3 :
			tmp->IsMoving = false;
			tmp->HomeState = homEnd;
			tmp->LimitN = true;
			tmp->LP = 0;
		break;
	}
}
//---------------------------------------------------------------------------

//void _fastcall _HWEngineSimul::MotorMovingScenario()
void _fastcall _HWEngineSimul::MotorMovingScenario(_JobData* Data)
{
	S_SIMUL_MOTOR* tmp = NULL;

	TList* List = MOTOR->LockList();

	try
	{
		for( int i = 0; i < List->Count; i++ )
		{
			tmp = (S_SIMUL_MOTOR *) List->Items[i];
			if( tmp->IsMoving == true )
			{
				if( tmp->LP == tmp->TargetP )
				{
					tmp->IsMoving = false;
				}
				else
				{
					Moving(tmp->Name);
				}
			}
		}
	}
	__finally
	{
		MOTOR->UnlockList();
	}
}
//---------------------------------------------------------------------------

void _HWEngineSimul::Moving(String Name)
{
	S_SIMUL_MOTOR* tmpMotor;
	TMotorMcx314Parameter* tmpM;
	double PassedTime;
	double tmpV;

	tmpMotor = FindMotor(Name);
	if( tmpMotor == NULL ) return;

	PassedTime = GetCurrentTime() - tmpMotor->MovingStartTime;

	if( PassedTime == 0 ) return;
	PassedTime = PassedTime / 1000;

	if( HWCommon->KindOfMotor == "MC8020" ) //cglim 20220829
	{
		tmpM = MotorMC8020->FindMotor(Name);
	}
	else
	{
		tmpM = Motor->FindMotor(Name);
	}

	if( tmpM != NULL ) // Linear Motor는 제외
	{
		if( tmpM->Coordinate == cooMicron ) tmpV = tmpMotor->V * 1000;
		else if(tmpM->Coordinate == cooRadian )
		{
			tmpV = tmpMotor->V;
		}
	}
	else
	{
		tmpV = tmpMotor->V * 1000;
	}

	if( tmpMotor->LP < tmpMotor->TargetP )
	{
		tmpMotor->LP = tmpMotor->StartP + PassedTime * tmpV;

		if( tmpMotor->LP > tmpMotor->TargetP )
		{
			tmpMotor->LP = tmpMotor->TargetP;
		}
	}
	else
	{
		tmpMotor->LP = tmpMotor->StartP - PassedTime * tmpV;

		if( tmpMotor->LP < tmpMotor->TargetP )
		{
			tmpMotor->LP = tmpMotor->TargetP;
		}
	}

	if( tmpMotor->LP <= 0 )
	{
		tmpMotor->LimitN = true;
		for( int i = 0; i < 4; i++ )
		{
			tmpMotor->GetEdge[i] = false;
			tmpMotor->SetEdge[i] = false;
		}

		// Linear Motor는 -(마이너스) 위치값도 쓰기때문에  제외
		if( tmpM != NULL )
	    {
			tmpMotor->IsMoving = false;
		}
	}
	else if( tmpMotor->LP > 0 )
	{
		tmpMotor->LimitN = false;

		for( int i = 0; i < 4; i++ )
		{
			if( tmpMotor->GetEdge[i] == true )
			{
				tmpMotor->IsMoving = false;
				break;
            }
		}
	}

	for( int i = 0; i < 4; i++ )
	{
		if( tmpMotor->IsMoving == false ) tmpMotor->SetEdge[i] = false;

		if( tmpMotor->SetEdge[i] && GetCurrentTime()- tmpMotor->EdgeSetTime > 1000 )
		{
			tmpMotor->SetEdge[i] = false;
        	tmpMotor->GetEdge[i] = true;
        }
	}
}
//---------------------------------------------------------------------------

void _HWEngineSimul::SetCMoveN(String Name, bool OnOff)
{
	if( OnOff == false ) return;

	S_SIMUL_MOTOR* tmpMotor;

	double PassedTime;

	tmpMotor = FindMotor(Name);

	if( tmpMotor->LimitN == true ) return;

	if( tmpMotor->IsMoving == false )
	{
		tmpMotor->StartP   = tmpMotor->LP;
		tmpMotor->IsMoving = true;
		tmpMotor->TargetP  = -999999999;
		tmpMotor->MovingStartTime = GetCurrentTime();
	}
}
//---------------------------------------------------------------------------

void _HWEngineSimul::SetCMoveP(String Name, bool OnOff)
{
	if( OnOff == false ) return;

	S_SIMUL_MOTOR* tmpMotor;

	tmpMotor = FindMotor(Name);

	if( tmpMotor->LimitP == true ) return;

	if( tmpMotor->IsMoving == false )
	{
		tmpMotor->StartP   = tmpMotor->LP;
		tmpMotor->IsMoving = true;
		tmpMotor->TargetP  = 999999999; // 무한대
		tmpMotor->MovingStartTime = GetCurrentTime();
	}
}
//---------------------------------------------------------------------------
