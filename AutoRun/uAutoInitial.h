//---------------------------------------------------------------------------

#ifndef uAutoInitialH
#define uAutoInitialH
//---------------------------------------------------------------------------
#include "uJobDataList.h"
/**
    @brief Home Search 수행하는 Class
    진행상황에 대한 UI 는 frmIntialize 에서 표시한다
*/
//---------------------------------------------------------------------------

class _AutoInitial
{

private :
    int HomeSeq;

    /**
        @brief frminitialize Form 에 진행상황을 표시하기 위한 Message
    */
	AnsiString HomeMsg;

    int Percent;

public :
	_AutoInitial();
	~_AutoInitial();

	bool Init_Running_flag;

public :

    /**
        @brief 실질적인 Home Search 를 한다.
    */

    void _fastcall Initialize(_JobData *Data);

    /**
        @brief Linear Motor 에 대한 Home Search
    */
	void _fastcall LinearInit(_JobData *Data);

	/**
		@brief Stage/Theta Motor 에 대한 Home Search
	*/
    void _fastcall StageInit(_JobData *Data);

    /**
        @brief Home search 완료 후 초기 위치로 이동  
    */
	void _fastcall MoveToFirstPosition(_JobData *Data);

	void _fastcall _AutoInitial::MotorInit(_JobData* Data);

};
extern _AutoInitial *AutoInitial;
#endif
