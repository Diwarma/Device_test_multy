#include "errors.h"

ERR_CODE SubsystemError = 0;

ERR_CODE GetSubsystemError(){
	return SubsystemError;
}

void SetSubsystemError(ERR_CODE errcode){
	SubsystemError = errcode;
}
