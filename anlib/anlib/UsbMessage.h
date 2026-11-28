#pragma once
#include "types.h"
#include "usb_proto.h"
#include <stddef.h>

class UsbMessage {
public:
	UsbMessage(bool Write, ADDR Addr, BYTE Size, WORD* Data);

	BYTE* getSendBuf();
	BYTE* getRecvBuf();
	void getData(WORD* Data);

	int RecvSize = 4;
	int SendSize = 4;

private:
	void makeMessage(ADDR Addr, BYTE Size, WORD* Data);
	void wordToByte(WORD* Data, size_t Size, BYTE* Buf);
	void byteToWord(BYTE* Buf, size_t Size, WORD* Data);

	BYTE SendBuf[PROTOCOL_MAX_MESSAGE_LENGTH];
	BYTE RecvBuf[PROTOCOL_MAX_MESSAGE_LENGTH];
	BYTE Type;
};

