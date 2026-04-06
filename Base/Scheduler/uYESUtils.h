//---------------------------------------------------------------------------

#ifndef uYESUtilsH
#define uYESUtilsH

//---------------------------------------------------------------------------
class YESTimeOut
{
	private :
		TDateTime TimeStamp;
		bool CheckFlag;
		int  TimeOutData ;

	public :
		YESTimeOut();
		~YESTimeOut();

		void SetTime(int time);
		void Release();
		void Reset();
		
		bool CheckTimeOutMilisec();
		bool CheckTimeOutSecond();
		bool CheckTimeOutMinute();
		bool CheckTimeOutHour();
};

class YESDelay
{
	private :
		TDateTime TimeStamp;
		bool CheckFlag;
		int  TimeOutData ;

	public :
		YESDelay();
		~YESDelay();

		void SetTime(int time);
		void Release();
		void Reset();

		bool CheckDelayMilisec();
		bool CheckTimeOutSecond();
		bool CheckTimeOutMinute();
		bool CheckTimeOutHour();
};

class YESElapsedTime
{
	private :
		TDateTime mTimeStamp;
		bool 	  mRunFlag;

	public :
		YESElapsedTime();
		~YESElapsedTime();

		TDateTime GetElapsedTime();
		void Start();
		void Stop();
		__property bool Enabled = { read = mRunFlag};

};

#endif
