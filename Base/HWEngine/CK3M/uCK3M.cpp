// ---------------------------------------------------------------------------

#include <vcl.h>

#pragma hdrstop

#include "uCK3M.h"
#include "uCK3MDriver.h"
#include <memory>
// ---------------------------------------------------------------------------
#pragma package(smart_init)

TCK3M* CK3M;

__fastcall TCK3M::TCK3M()
{
	LstLinear = new TThreadList;

	CK3MDriver = new TCK3MDriver;

	LoadData();

	ID = 0;

	FOpened = false;
}
// ---------------------------------------------------------------------------

bool TCK3M::Open()
{

	FOpened = CK3MDriver->Open(ID);
	return FOpened;
}
// ---------------------------------------------------------------------------

void TCK3M::Close() {
	if (FOpened)
		CK3MDriver->Close(ID);
	FOpened = false;
}
// ---------------------------------------------------------------------------

__fastcall TCK3M::~TCK3M() {
	Clear();
	delete CK3MDriver;

	Close();
	//cglim 20220825
//	delete CK3MDriver;
}
// ---------------------------------------------------------------------------

void TCK3M::Clear() {
	TList *tmpList = LstLinear->LockList();

	try {
		for (int i = 0; i < tmpList->Count; i++) {
			_CK3MData *tmp = (_CK3MData*)tmpList->Items[i];
			delete tmp;
		}

		tmpList->Clear();
	}
	__finally {
		LstLinear->UnlockList();
	}
}
// ---------------------------------------------------------------------------

void TCK3M::LoadData() {
	Clear();

	String Path = ExtractFilePath(Application->ExeName);
	Path = Path + "CK3M.lst";

	std::auto_ptr<TStringList>stList(new TStringList);

//	TStringList *SubList = new TStringList;
	std::auto_ptr<TStringList > SubList(new TStringList);

	SubList->StrictDelimiter = true;
	SubList->Delimiter = '\t';

	stList->LoadFromFile(Path);

	TList *tmpList = LstLinear->LockList();

	try {
		for (int nRow = 1; nRow < stList->Count; nRow++) {
			_CK3MData *tmp = new _CK3MData();

			SubList->Clear();

			if (Trim(stList->Strings[nRow]) == "")
				continue; // Data가 빈공간은 패스 ~

			SubList->DelimitedText = Trim(stList->Strings[nRow]);

			tmp->Name = SubList->Strings[1];
			tmp->AxisNo = SubList->Strings[2].ToInt();
			tmp->MaxV = SubList->Strings[3].ToInt();
			tmp->AccTime = SubList->Strings[4].ToDouble();
			tmp->CstToMicro = SubList->Strings[5].ToDouble();
			tmpList->Add(tmp);
		}
//		delete SubList;
	}
	__finally {
		LstLinear->UnlockList();
	}
}
// ---------------------------------------------------------------------------

_CK3MData* TCK3M::FindLinear(String Name) {
	TList *tmpList = LstLinear->LockList();

	_CK3MData *tmp = NULL;

	try {
		for (int i = 0; i < tmpList->Count; i++) {
			tmp = (_CK3MData*)tmpList->Items[i];
			if (tmp->Name == Name) {
				return tmp;
			}
		}
		return NULL;
	}
	__finally {
		LstLinear->UnlockList();
	}

	return NULL;
}
// ---------------------------------------------------------------------------

String TCK3M::Command(String Cmd) {
	return CK3MDriver->Command(Cmd);
}
// ---------------------------------------------------------------------------

void TCK3M::CMoveP(String Name) {
	_CK3MData *tmp = FindLinear(Name);

	CK3MDriver->CMoveP(tmp->AxisNo);
}
// ---------------------------------------------------------------------------

void TCK3M::CMoveN(String Name) {
	_CK3MData *tmp = FindLinear(Name);

	CK3MDriver->CMoveN(tmp->AxisNo);
}
// ---------------------------------------------------------------------------

bool TCK3M::GetIsMoving(String Name) {
	_CK3MData *tmp = FindLinear(Name);

	return !CK3MDriver->Inposition(tmp->AxisNo);
}
// ---------------------------------------------------------------------------

bool TCK3M::IsHome(String Name) {
	_CK3MData *tmp = FindLinear(Name);

	return CK3MDriver->IsHome(tmp->AxisNo);
}
// ---------------------------------------------------------------------------

void TCK3M::SetSpeed(String Name, float speed) {
	_CK3MData *tmp = FindLinear(Name);

//	speed = speed * tmp->CstToMicro;
	return CK3MDriver->Speed(tmp->AxisNo, speed);
}
// ---------------------------------------------------------------------------

float TCK3M::GetSpeed(String Name) {
	_CK3MData *tmp = FindLinear(Name);

	float Speed = CK3MDriver->GetSpeed(tmp->AxisNo);
//	Speed = Speed / tmp->CstToMicro;
	return Speed;
}
// ---------------------------------------------------------------------------

float TCK3M::GetPosError(int Index) {
	float PosError = CK3MDriver->GetPosError(Index);
	return PosError;
}
// ---------------------------------------------------------------------------

void TCK3M::Move(String Name, float pos) {
	_CK3MData *tmp = FindLinear(Name);

	return CK3MDriver->Move(tmp->AxisNo, UMToCts(Name, pos));
}
// ---------------------------------------------------------------------------

bool TCK3M::GetAmpFault(String Name) {
	_CK3MData *tmp = FindLinear(Name);

	return CK3MDriver->AmpFault(tmp->AxisNo);
}
// ---------------------------------------------------------------------------

bool TCK3M::GetFollowingError(String Name) {
	_CK3MData *tmp = FindLinear(Name);

	return CK3MDriver->FollowingError(tmp->AxisNo);
}
// ---------------------------------------------------------------------------

bool TCK3M::OpenLoop(String Name) {
	_CK3MData *tmp = FindLinear(Name);

	return CK3MDriver->OpenLoop(tmp->AxisNo);
}
// ---------------------------------------------------------------------------

float TCK3M::GetReadlp(String Name) {
	_CK3MData *tmp = FindLinear(Name);

	float posData = 0.0;

	posData = CK3MDriver->ReadCts(tmp->AxisNo);
	posData = CtsToUM(Name, posData);
	return posData;
}
// ---------------------------------------------------------------------------

float TCK3M::CtsToUM(String Name, float cts) {
	_CK3MData *tmp = FindLinear(Name);

	return cts / tmp->CstToMicro;
}
// ---------------------------------------------------------------------------

float TCK3M::UMToCts(String Name, float um) {
	_CK3MData *tmp = FindLinear(Name);

	return um * tmp->CstToMicro;
}
// ---------------------------------------------------------------------------

void TCK3M::Stop(String Name) {
	_CK3MData *tmp = FindLinear(Name);

	return CK3MDriver->Stop(tmp->AxisNo);
}
// ---------------------------------------------------------------------------

bool TCK3M::Exist(String Name) {
	_CK3MData *tmp = FindLinear(Name);

	if (tmp != NULL) {
		return true;
	}
	else {
		return false;
	}
}
// ---------------------------------------------------------------------------

float TCK3M::GetMaxV(String Name) {
	_CK3MData *tmp = FindLinear(Name);

	return tmp->MaxV;
}
// ---------------------------------------------------------------------------

bool TCK3M::IsMovingAll() {
	TList *tmpList = LstLinear->LockList();

	_CK3MData *tmp;

	try {
		for (int i = 0; i < tmpList->Count; i++) {
			if (IsMoving[tmp->Name] == true) {
				return true;
			}
		}
	}
	__finally {
		LstLinear->UnlockList();
	}
	return false;
}
// ---------------------------------------------------------------------------

float TCK3M::GetAccTime(String Name) {
	return 0;
}
// ---------------------------------------------------------------------------

void TCK3M::SetAccTime(String Name, float time) {
	_CK3MData *tmp = FindLinear(Name);

	return CK3MDriver->AccTime(tmp->AxisNo, time);
}
// ---------------------------------------------------------------------------

void TCK3M::GetLinearList(TStringList* motorlist) {
	TList *tmpList = LstLinear->LockList();

	try {
		_CK3MData *tmpInfo;

		for (int i = 0; i < tmpList->Count; i++) {
			tmpInfo = (_CK3MData*) tmpList->Items[i];
			String tmpStr = Trim(tmpInfo->Name);
			if (tmpStr != "")
				motorlist->Add(tmpStr);
		}
	}
	__finally {
		LstLinear->UnlockList();
	}
}
// ---------------------------------------------------------------------------
