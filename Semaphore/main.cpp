#include<Windows.h>
#include<iostream>
using std::cin;
using std::cout;
using std::endl;

#define MAX_SEM_COUNT	3
#define THREADCOUNT		5

HANDLE g_hSemaphore;
DWORD WINAPI ThreadProc(LPVOID lpParam);

void main()
{
	setlocale(LC_ALL, "");

	g_hSemaphore = CreateSemaphore
	(
		NULL,	
		MAX_SEM_COUNT,	
		MAX_SEM_COUNT,	
		NULL	
	);

	if (g_hSemaphore == NULL)
	{
		printf("CreateSemaphore error:%d", GetLastError());
		return;
	}

	HANDLE hThread[THREADCOUNT];
	//DWORD ThreadID[THREADCOUNT];
	//INT i;

	for (INT i = 0; i < THREADCOUNT; i++)
	{
		hThread[i] = CreateThread
		(
			NULL,
			0,
			(LPTHREAD_START_ROUTINE)ThreadProc,
			NULL,
			0,
			NULL//&ThreadID[i]
		);
		if (hThread[i] == NULL)
		{
			printf("Thread creation failed with error: %d", GetLastError());
			return;
		}
	}

	WaitForMultipleObjects(THREADCOUNT, hThread, TRUE, INFINITE);

	for (INT i = 0; i < THREADCOUNT; i++)
	{
		CloseHandle(hThread[i]);
	}
	CloseHandle(g_hSemaphore);

}

DWORD WINAPI ThreadProc(LPVOID lpParam)
{
	UNREFERENCED_PARAMETER(lpParam);

	DWORD dwWaitResult;
	BOOL bContinue = TRUE;
	BOOL bWaitMessage = FALSE;
	while (bContinue)
	{
		dwWaitResult = WaitForSingleObject(g_hSemaphore, 0);
		switch (dwWaitResult)
		{
		case WAIT_TIMEOUT:
			if (bWaitMessage == FALSE)
			{
				printf("Thread %d: нет свободных колонок, стою в очереди \n", GetCurrentThreadId());
				bWaitMessage = TRUE;
			}
			break;
		case WAIT_OBJECT_0:
			printf("Thread %d: заправляемся\n", GetCurrentThreadId());//https://legacy.cplusplus.com/reference/cstdio/printf/?kw=printf
			Sleep(5);
			bContinue = FALSE;
			printf("Thread %d: заправка прошла успешно, сваливаем\n", GetCurrentThreadId());

			if (!ReleaseSemaphore(g_hSemaphore, 1, NULL))//https://learn.microsoft.com/en-us/windows/win32/api/synchapi/nf-synchapi-releasesemaphore
				printf("ReleaseSemaphore error: %d", GetLastError());
		}
	}
	return TRUE;
}