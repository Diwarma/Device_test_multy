#ifndef _ACCESS_PLATFORM_H_
#define _ACCESS_PLATFORM_H_

#if defined(WIN32) || defined(_WIN64)
	#ifndef DRV_RTX
		#define DRV_RTX			1
	#endif
	#ifndef MSP_WIN32
		#ifndef UNDER_RTSS
			#define MSP_WIN32	1
			#define MSP_RTSS	0
		#else
			#define MSP_WIN32	0
			#define MSP_RTSS	1
		#endif
	#endif
#else
	#ifdef DRV_RTX
		#undef DRV_RTX
	#endif
	#define DRV_RTX		0
	#define MSP_WIN32	0
	#define MSP_RTSS	0
#endif

#if MSP_RTSS
	#ifdef DRV_PCI
		#undef DRV_PCI
	#endif
	#define DRV_PCI			0
	#ifdef DRV_USB
		#undef DRV_USB
	#endif
	#define DRV_USB			0
#endif

#ifndef DRV_PCI
	#define DRV_PCI 1
#endif

#ifndef DRV_USB
	#define DRV_USB	1
#endif

#ifndef DRV_NULL
	#define DRV_NULL			1
#endif

/* VISA bus driver */

#if defined(__linux__) || MSP_RTSS
	#ifdef DRV_VISA
		#undef DRV_VISA
	#endif
	#define DRV_VISA			0
#endif

#ifndef DRV_VISA
	#define DRV_VISA			1
#endif

//#if !DRV_VISA &&! defined(DRV_VISA_SIM)
//	#define DRV_VISA_SIM		1
//#endif
#ifndef DRV_VISA_SIM
	#define DRV_VISA_SIM		0
#endif


/* /VISA bus driver */

//(Ёкспериментальна¤ пока) блокировка (сериализаци¤) MP_Exchange
	#define MP_EXCHANGE_LOCK_NONE 0
	#define MP_EXCHANGE_LOCK_LOCAL 1
	#define MP_EXCHANGE_LOCK_GLOBAL 2
	//GLOBAL не реализовано!
#if defined(WIN32) || defined(_WIN64)
	#define MP_EXCHANGE_LOCK MP_EXCHANGE_LOCK_LOCAL
#else
	#define MP_EXCHANGE_LOCK MP_EXCHANGE_LOCK_NONE
#endif

#endif
