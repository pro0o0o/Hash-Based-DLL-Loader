#define _CRT_SECURE_NO_WARNINGS
#include <phnt_windows.h>
#include <phnt.h>
#include <stdio.h>
#define INITIAL_HASH	3731		
#define INITIAL_SEED	7		
DWORD chash2(wchar_t* str) {
	ULONG Hash = INITIAL_HASH;
	INT c;

	while (c = *str++)
		Hash = ((Hash << INITIAL_SEED) + Hash) + c;

	return Hash;
}
#pragma comment(lib, "ntdll")

typedef INT(WINAPI* y)(_In_opt_ HWND m, _In_opt_ LPCWSTR n, _In_opt_ LPCWSTR o, _In_ UINT p);
PVOID LdrLoadDllViaHashing(unsigned int hash) {

	UNICODE_STRING uDirPath;
	UNICODE_STRING uFilterName;
	HANDLE hDir;
	NTSTATUS nStatus;
	IO_STATUS_BLOCK ioStatus;
	RtlInitUnicodeString(&uDirPath, L"\\??\\C:\\Windows\\System32");
	RtlInitUnicodeString(&uFilterName, L"*.dll");
	OBJECT_ATTRIBUTES oObjectAttributes = RTL_CONSTANT_OBJECT_ATTRIBUTES(&uDirPath, 0);
	NtOpenFile(&hDir, FILE_DIRECTORY_FILE | SYNCHRONIZE, &oObjectAttributes, &ioStatus, FILE_SHARE_READ, FILE_SYNCHRONOUS_IO_NONALERT);
	BYTE bBuffer[1 << 11];
	for (;;) {
		nStatus = NtQueryDirectoryFile(hDir, NULL, NULL, NULL, &ioStatus, bBuffer, sizeof(bBuffer), FileDirectoryInformation, FALSE, &uFilterName, FALSE);
		if (!NT_SUCCESS(nStatus)) {
			break;
		}
		PFILE_DIRECTORY_INFORMATION pfDir = (PFILE_DIRECTORY_INFORMATION)bBuffer;
		while (TRUE) {
			WCHAR wString[512];
			wcscpy(wString, pfDir->FileName);
			wString[pfDir->FileNameLength / 2] = L'\0';
			if (pfDir->NextEntryOffset == 0) { break; };
			if (chash2(wString) == hash) { 
				UNICODE_STRING uDllName; RtlInitUnicodeString(&uDllName, wString);
				PVOID pHandle;
				LdrLoadDll(NULL, 0, &uDllName, &pHandle);
				NtClose(hDir);
				return pHandle;
			}
			pfDir = (PFILE_DIRECTORY_INFORMATION)((PBYTE)pfDir + pfDir->NextEntryOffset);

		}
	}
}

PVOID l(unsigned int hash) {
	PLIST_ENTRY Head = &NtCurrentPeb()->Ldr->InMemoryOrderModuleList;
	for (PLIST_ENTRY Next = Head->Flink; Next != Head; Next = Next->Flink) {
		PLDR_DATA_TABLE_ENTRY pldTable = CONTAINING_RECORD(Next, LDR_DATA_TABLE_ENTRY, InMemoryOrderLinks);
		UNICODE_STRING uUpCaseStringName;
		RtlInitUnicodeString(&uUpCaseStringName, L"");
		RtlUpcaseUnicodeString(&uUpCaseStringName, &pldTable->BaseDllName, TRUE);
		uUpCaseStringName.Buffer[uUpCaseStringName.Length / 2] = '\0';
		printf("%wZ ---- %0.2X\n", uUpCaseStringName, chash2(uUpCaseStringName.Buffer));
		if (hash == chash2(uUpCaseStringName.Buffer)) {
			RtlFreeUnicodeString(&uUpCaseStringName);
			return pldTable->DllBase;
		}
	}
}

int main() {
	PVOID pHandle = LdrLoadDllViaHashing(0x342CC5A1);
	UNICODE_STRING test;

	PVOID Dll;
	ANSI_STRING aString;

	RtlInitAnsiString(&aString, "MessageBoxW");
	PVOID LibraryHandle;
	NTSTATUS status = LdrGetProcedureAddress(pHandle, &aString, 0, &LibraryHandle);
	y Msgbox = (y)LibraryHandle;
	Msgbox(NULL, L"tEST", L"TEST", MB_OK);
	LdrUnloadDll(pHandle);
	return 0;
}