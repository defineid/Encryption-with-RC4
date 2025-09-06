#include <Windows.h>
#include <stdio.h>

typedef void(WINAPI* LoadDll)();


typedef struct {

    DWORD Length;
    DWORD MaximumLength;
    PVOID Buffer;

}USTRING;

typedef NTSTATUS(NTAPI* fnSystemFunction032)(

    struct USTRING* Data,
    struct USTRING* Key
    );


BOOL Rc4EncryptionViaSystemFunc032(PBYTE pRc4Key, PBYTE pPayloadData, DWORD dwRc4KeySize, DWORD sPayloadSize) {

    NTSTATUS STATUS = NULL;

    USTRING Data = {.Buffer = pPayloadData, .Length = sPayloadSize, .MaximumLength = sPayloadSize };
    USTRING Key = { .Buffer = pRc4Key, .Length = dwRc4KeySize, .MaximumLength = dwRc4KeySize };

    fnSystemFunction032 SystemFunction032 = (fnSystemFunction032)GetProcAddress(LoadLibraryA("Advapi32"), "SystemFunction032");

    if ((STATUS = SystemFunction032(&Data, &Key)) != 0x0) {
        printf("[!] SystemFunction032 FAILED With Error: 0x%0.8X \n", STATUS);
        return FALSE;
    }

    return TRUE;
    
}

unsigned char shellcode[] = {

    "your shell code"
};

unsigned char key[] = { 0x00, 0x01,0x02,0x03,0x04,0x05,0x06,0x07,0x08,0x09,0x0A,0x0B,0x0C, 0x0D,0x0E,0x0 };

int main() {

    printf("Address app memorey: %p\n", shellcode);

    if (!Rc4EncryptionViaSystemFunc032(key, shellcode, sizeof(key), sizeof(shellcode))) {

        printf("false");
        return -1;

    }

    printf("[#] Press enter to Decrypt ...");
    getchar();

    if (!Rc4EncryptionViaSystemFunc032(key, shellcode, sizeof(key), sizeof(shellcode))) {

        printf("false");
        return -1;

    }
    printf("[i] shellcode : %s\n", (char*)shellcode);
    getchar();

    return 0;
}
