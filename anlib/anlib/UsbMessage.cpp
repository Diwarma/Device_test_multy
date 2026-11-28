#include "UsbMessage.h"


UsbMessage::UsbMessage(bool Write, ADDR Addr, BYTE Size, WORD* Data){
	Type = Write ? PROTOCOL_TYPE_WRITE : PROTOCOL_TYPE_READ;
	makeMessage(Addr, Size, Data);
}

BYTE* UsbMessage::getSendBuf(){
	return &SendBuf[0];
}

BYTE* UsbMessage::getRecvBuf(){
	return &RecvBuf[0];
}

void UsbMessage::makeMessage(ADDR Addr, BYTE Size, WORD* Data){
	SendBuf[0] = PROTOCOL_MAGIC_START;
	SendBuf[1] = Type + Size;
	wordToByte(&Addr, 1, &SendBuf[PROTOCOL_OFFSET_ADDR]);
	if (Type == PROTOCOL_TYPE_WRITE) {
		wordToByte(Data, Size, &SendBuf[PROTOCOL_OFFSET_DATA]);
		SendSize += Size * 2;
	}
	else
		RecvSize += Size * 2;
}

void UsbMessage::getData(WORD* Data){
	if (Type == PROTOCOL_TYPE_READ)
		byteToWord(&RecvBuf[PROTOCOL_OFFSET_DATA], (RecvSize - PROTOCOL_OFFSET_DATA) / 2, Data);
}

void UsbMessage::wordToByte(WORD* Data, size_t Size, BYTE* Buf){
	for (int i = 0; i < Size; i++) {
		Buf[i * 2] = Data[i] & 0xFF;
		Buf[i * 2 + 1] = (Data[i] >> 8) & 0xFF;
	}
}

void UsbMessage::byteToWord(BYTE* Buf, size_t Size, WORD* Data){
	for (int i = 0; i < Size; i++)
		Data[i] = Buf[i * 2] + (Buf[i * 2 + 1] << 8);
}