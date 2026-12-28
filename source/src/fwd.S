.intel_syntax noprefix
.text
.globl _f_CloseDriver
_f_CloseDriver: jmp dword ptr [_fwdPtr+0]
.globl _f_DefDriverProc
_f_DefDriverProc: jmp dword ptr [_fwdPtr+4]
.globl _f_DriverCallback
_f_DriverCallback: jmp dword ptr [_fwdPtr+8]
.globl _f_DrvGetModuleHandle
_f_DrvGetModuleHandle: jmp dword ptr [_fwdPtr+12]
.globl _f_GetDriverModuleHandle
_f_GetDriverModuleHandle: jmp dword ptr [_fwdPtr+16]
.globl _f_NotifyCallbackData
_f_NotifyCallbackData: jmp dword ptr [_fwdPtr+20]
.globl _f_OpenDriver
_f_OpenDriver: jmp dword ptr [_fwdPtr+24]
.globl _f_PlaySound
_f_PlaySound: jmp dword ptr [_fwdPtr+28]
.globl _f_PlaySoundA
_f_PlaySoundA: jmp dword ptr [_fwdPtr+32]
.globl _f_PlaySoundW
_f_PlaySoundW: jmp dword ptr [_fwdPtr+36]
.globl _f_SendDriverMessage
_f_SendDriverMessage: jmp dword ptr [_fwdPtr+40]
.globl _f_WOW32DriverCallback
_f_WOW32DriverCallback: jmp dword ptr [_fwdPtr+44]
.globl _f_WOW32ResolveMultiMediaHandle
_f_WOW32ResolveMultiMediaHandle: jmp dword ptr [_fwdPtr+48]
.globl _f_WOWAppExit
_f_WOWAppExit: jmp dword ptr [_fwdPtr+52]
.globl _f_aux32Message
_f_aux32Message: jmp dword ptr [_fwdPtr+56]
.globl _f_auxGetDevCapsA
_f_auxGetDevCapsA: jmp dword ptr [_fwdPtr+60]
.globl _f_auxGetDevCapsW
_f_auxGetDevCapsW: jmp dword ptr [_fwdPtr+64]
.globl _f_auxGetNumDevs
_f_auxGetNumDevs: jmp dword ptr [_fwdPtr+68]
.globl _f_auxGetVolume
_f_auxGetVolume: jmp dword ptr [_fwdPtr+72]
.globl _f_auxOutMessage
_f_auxOutMessage: jmp dword ptr [_fwdPtr+76]
.globl _f_auxSetVolume
_f_auxSetVolume: jmp dword ptr [_fwdPtr+80]
.globl _f_joy32Message
_f_joy32Message: jmp dword ptr [_fwdPtr+84]
.globl _f_joyConfigChanged
_f_joyConfigChanged: jmp dword ptr [_fwdPtr+88]
.globl _f_joyGetDevCapsA
_f_joyGetDevCapsA: jmp dword ptr [_fwdPtr+92]
.globl _f_joyGetDevCapsW
_f_joyGetDevCapsW: jmp dword ptr [_fwdPtr+96]
.globl _f_joyGetNumDevs
_f_joyGetNumDevs: jmp dword ptr [_fwdPtr+100]
.globl _f_joyGetPos
_f_joyGetPos: jmp dword ptr [_fwdPtr+104]
.globl _f_joyGetPosEx
_f_joyGetPosEx: jmp dword ptr [_fwdPtr+108]
.globl _f_joyGetThreshold
_f_joyGetThreshold: jmp dword ptr [_fwdPtr+112]
.globl _f_joyReleaseCapture
_f_joyReleaseCapture: jmp dword ptr [_fwdPtr+116]
.globl _f_joySetCapture
_f_joySetCapture: jmp dword ptr [_fwdPtr+120]
.globl _f_joySetThreshold
_f_joySetThreshold: jmp dword ptr [_fwdPtr+124]
.globl _f_mci32Message
_f_mci32Message: jmp dword ptr [_fwdPtr+128]
.globl _f_mciDriverNotify
_f_mciDriverNotify: jmp dword ptr [_fwdPtr+132]
.globl _f_mciDriverYield
_f_mciDriverYield: jmp dword ptr [_fwdPtr+136]
.globl _f_mciExecute
_f_mciExecute: jmp dword ptr [_fwdPtr+140]
.globl _f_mciFreeCommandResource
_f_mciFreeCommandResource: jmp dword ptr [_fwdPtr+144]
.globl _f_mciGetCreatorTask
_f_mciGetCreatorTask: jmp dword ptr [_fwdPtr+148]
.globl _f_mciGetDeviceIDA
_f_mciGetDeviceIDA: jmp dword ptr [_fwdPtr+152]
.globl _f_mciGetDeviceIDFromElementIDA
_f_mciGetDeviceIDFromElementIDA: jmp dword ptr [_fwdPtr+156]
.globl _f_mciGetDeviceIDFromElementIDW
_f_mciGetDeviceIDFromElementIDW: jmp dword ptr [_fwdPtr+160]
.globl _f_mciGetDeviceIDW
_f_mciGetDeviceIDW: jmp dword ptr [_fwdPtr+164]
.globl _f_mciGetDriverData
_f_mciGetDriverData: jmp dword ptr [_fwdPtr+168]
.globl _f_mciGetErrorStringA
_f_mciGetErrorStringA: jmp dword ptr [_fwdPtr+172]
.globl _f_mciGetErrorStringW
_f_mciGetErrorStringW: jmp dword ptr [_fwdPtr+176]
.globl _f_mciGetYieldProc
_f_mciGetYieldProc: jmp dword ptr [_fwdPtr+180]
.globl _f_mciLoadCommandResource
_f_mciLoadCommandResource: jmp dword ptr [_fwdPtr+184]
.globl _f_mciSendCommandA
_f_mciSendCommandA: jmp dword ptr [_fwdPtr+188]
.globl _f_mciSendCommandW
_f_mciSendCommandW: jmp dword ptr [_fwdPtr+192]
.globl _f_mciSendStringA
_f_mciSendStringA: jmp dword ptr [_fwdPtr+196]
.globl _f_mciSendStringW
_f_mciSendStringW: jmp dword ptr [_fwdPtr+200]
.globl _f_mciSetDriverData
_f_mciSetDriverData: jmp dword ptr [_fwdPtr+204]
.globl _f_mciSetYieldProc
_f_mciSetYieldProc: jmp dword ptr [_fwdPtr+208]
.globl _f_mid32Message
_f_mid32Message: jmp dword ptr [_fwdPtr+212]
.globl _f_midiConnect
_f_midiConnect: jmp dword ptr [_fwdPtr+216]
.globl _f_midiDisconnect
_f_midiDisconnect: jmp dword ptr [_fwdPtr+220]
.globl _f_midiInAddBuffer
_f_midiInAddBuffer: jmp dword ptr [_fwdPtr+224]
.globl _f_midiInClose
_f_midiInClose: jmp dword ptr [_fwdPtr+228]
.globl _f_midiInGetDevCapsA
_f_midiInGetDevCapsA: jmp dword ptr [_fwdPtr+232]
.globl _f_midiInGetDevCapsW
_f_midiInGetDevCapsW: jmp dword ptr [_fwdPtr+236]
.globl _f_midiInGetErrorTextA
_f_midiInGetErrorTextA: jmp dword ptr [_fwdPtr+240]
.globl _f_midiInGetErrorTextW
_f_midiInGetErrorTextW: jmp dword ptr [_fwdPtr+244]
.globl _f_midiInGetID
_f_midiInGetID: jmp dword ptr [_fwdPtr+248]
.globl _f_midiInGetNumDevs
_f_midiInGetNumDevs: jmp dword ptr [_fwdPtr+252]
.globl _f_midiInMessage
_f_midiInMessage: jmp dword ptr [_fwdPtr+256]
.globl _f_midiInOpen
_f_midiInOpen: jmp dword ptr [_fwdPtr+260]
.globl _f_midiInPrepareHeader
_f_midiInPrepareHeader: jmp dword ptr [_fwdPtr+264]
.globl _f_midiInReset
_f_midiInReset: jmp dword ptr [_fwdPtr+268]
.globl _f_midiInStart
_f_midiInStart: jmp dword ptr [_fwdPtr+272]
.globl _f_midiInStop
_f_midiInStop: jmp dword ptr [_fwdPtr+276]
.globl _f_midiInUnprepareHeader
_f_midiInUnprepareHeader: jmp dword ptr [_fwdPtr+280]
.globl _f_midiOutCacheDrumPatches
_f_midiOutCacheDrumPatches: jmp dword ptr [_fwdPtr+284]
.globl _f_midiOutCachePatches
_f_midiOutCachePatches: jmp dword ptr [_fwdPtr+288]
.globl _f_midiOutClose
_f_midiOutClose: jmp dword ptr [_fwdPtr+292]
.globl _f_midiOutGetDevCapsA
_f_midiOutGetDevCapsA: jmp dword ptr [_fwdPtr+296]
.globl _f_midiOutGetDevCapsW
_f_midiOutGetDevCapsW: jmp dword ptr [_fwdPtr+300]
.globl _f_midiOutGetErrorTextA
_f_midiOutGetErrorTextA: jmp dword ptr [_fwdPtr+304]
.globl _f_midiOutGetErrorTextW
_f_midiOutGetErrorTextW: jmp dword ptr [_fwdPtr+308]
.globl _f_midiOutGetID
_f_midiOutGetID: jmp dword ptr [_fwdPtr+312]
.globl _f_midiOutGetNumDevs
_f_midiOutGetNumDevs: jmp dword ptr [_fwdPtr+316]
.globl _f_midiOutGetVolume
_f_midiOutGetVolume: jmp dword ptr [_fwdPtr+320]
.globl _f_midiOutLongMsg
_f_midiOutLongMsg: jmp dword ptr [_fwdPtr+324]
.globl _f_midiOutMessage
_f_midiOutMessage: jmp dword ptr [_fwdPtr+328]
.globl _f_midiOutOpen
_f_midiOutOpen: jmp dword ptr [_fwdPtr+332]
.globl _f_midiOutPrepareHeader
_f_midiOutPrepareHeader: jmp dword ptr [_fwdPtr+336]
.globl _f_midiOutReset
_f_midiOutReset: jmp dword ptr [_fwdPtr+340]
.globl _f_midiOutSetVolume
_f_midiOutSetVolume: jmp dword ptr [_fwdPtr+344]
.globl _f_midiOutShortMsg
_f_midiOutShortMsg: jmp dword ptr [_fwdPtr+348]
.globl _f_midiOutUnprepareHeader
_f_midiOutUnprepareHeader: jmp dword ptr [_fwdPtr+352]
.globl _f_midiStreamClose
_f_midiStreamClose: jmp dword ptr [_fwdPtr+356]
.globl _f_midiStreamOpen
_f_midiStreamOpen: jmp dword ptr [_fwdPtr+360]
.globl _f_midiStreamOut
_f_midiStreamOut: jmp dword ptr [_fwdPtr+364]
.globl _f_midiStreamPause
_f_midiStreamPause: jmp dword ptr [_fwdPtr+368]
.globl _f_midiStreamPosition
_f_midiStreamPosition: jmp dword ptr [_fwdPtr+372]
.globl _f_midiStreamProperty
_f_midiStreamProperty: jmp dword ptr [_fwdPtr+376]
.globl _f_midiStreamRestart
_f_midiStreamRestart: jmp dword ptr [_fwdPtr+380]
.globl _f_midiStreamStop
_f_midiStreamStop: jmp dword ptr [_fwdPtr+384]
.globl _f_mixerClose
_f_mixerClose: jmp dword ptr [_fwdPtr+388]
.globl _f_mixerGetControlDetailsA
_f_mixerGetControlDetailsA: jmp dword ptr [_fwdPtr+392]
.globl _f_mixerGetControlDetailsW
_f_mixerGetControlDetailsW: jmp dword ptr [_fwdPtr+396]
.globl _f_mixerGetDevCapsA
_f_mixerGetDevCapsA: jmp dword ptr [_fwdPtr+400]
.globl _f_mixerGetDevCapsW
_f_mixerGetDevCapsW: jmp dword ptr [_fwdPtr+404]
.globl _f_mixerGetID
_f_mixerGetID: jmp dword ptr [_fwdPtr+408]
.globl _f_mixerGetLineControlsA
_f_mixerGetLineControlsA: jmp dword ptr [_fwdPtr+412]
.globl _f_mixerGetLineControlsW
_f_mixerGetLineControlsW: jmp dword ptr [_fwdPtr+416]
.globl _f_mixerGetLineInfoA
_f_mixerGetLineInfoA: jmp dword ptr [_fwdPtr+420]
.globl _f_mixerGetLineInfoW
_f_mixerGetLineInfoW: jmp dword ptr [_fwdPtr+424]
.globl _f_mixerGetNumDevs
_f_mixerGetNumDevs: jmp dword ptr [_fwdPtr+428]
.globl _f_mixerMessage
_f_mixerMessage: jmp dword ptr [_fwdPtr+432]
.globl _f_mixerOpen
_f_mixerOpen: jmp dword ptr [_fwdPtr+436]
.globl _f_mixerSetControlDetails
_f_mixerSetControlDetails: jmp dword ptr [_fwdPtr+440]
.globl _f_mmDrvInstall
_f_mmDrvInstall: jmp dword ptr [_fwdPtr+444]
.globl _f_mmGetCurrentTask
_f_mmGetCurrentTask: jmp dword ptr [_fwdPtr+448]
.globl _f_mmTaskBlock
_f_mmTaskBlock: jmp dword ptr [_fwdPtr+452]
.globl _f_mmTaskCreate
_f_mmTaskCreate: jmp dword ptr [_fwdPtr+456]
.globl _f_mmTaskSignal
_f_mmTaskSignal: jmp dword ptr [_fwdPtr+460]
.globl _f_mmTaskYield
_f_mmTaskYield: jmp dword ptr [_fwdPtr+464]
.globl _f_mmioAdvance
_f_mmioAdvance: jmp dword ptr [_fwdPtr+468]
.globl _f_mmioAscend
_f_mmioAscend: jmp dword ptr [_fwdPtr+472]
.globl _f_mmioClose
_f_mmioClose: jmp dword ptr [_fwdPtr+476]
.globl _f_mmioCreateChunk
_f_mmioCreateChunk: jmp dword ptr [_fwdPtr+480]
.globl _f_mmioDescend
_f_mmioDescend: jmp dword ptr [_fwdPtr+484]
.globl _f_mmioFlush
_f_mmioFlush: jmp dword ptr [_fwdPtr+488]
.globl _f_mmioGetInfo
_f_mmioGetInfo: jmp dword ptr [_fwdPtr+492]
.globl _f_mmioInstallIOProcA
_f_mmioInstallIOProcA: jmp dword ptr [_fwdPtr+496]
.globl _f_mmioInstallIOProcW
_f_mmioInstallIOProcW: jmp dword ptr [_fwdPtr+500]
.globl _f_mmioOpenA
_f_mmioOpenA: jmp dword ptr [_fwdPtr+504]
.globl _f_mmioOpenW
_f_mmioOpenW: jmp dword ptr [_fwdPtr+508]
.globl _f_mmioRead
_f_mmioRead: jmp dword ptr [_fwdPtr+512]
.globl _f_mmioRenameA
_f_mmioRenameA: jmp dword ptr [_fwdPtr+516]
.globl _f_mmioRenameW
_f_mmioRenameW: jmp dword ptr [_fwdPtr+520]
.globl _f_mmioSeek
_f_mmioSeek: jmp dword ptr [_fwdPtr+524]
.globl _f_mmioSendMessage
_f_mmioSendMessage: jmp dword ptr [_fwdPtr+528]
.globl _f_mmioSetBuffer
_f_mmioSetBuffer: jmp dword ptr [_fwdPtr+532]
.globl _f_mmioSetInfo
_f_mmioSetInfo: jmp dword ptr [_fwdPtr+536]
.globl _f_mmioStringToFOURCCA
_f_mmioStringToFOURCCA: jmp dword ptr [_fwdPtr+540]
.globl _f_mmioStringToFOURCCW
_f_mmioStringToFOURCCW: jmp dword ptr [_fwdPtr+544]
.globl _f_mmioWrite
_f_mmioWrite: jmp dword ptr [_fwdPtr+548]
.globl _f_mmsystemGetVersion
_f_mmsystemGetVersion: jmp dword ptr [_fwdPtr+552]
.globl _f_mod32Message
_f_mod32Message: jmp dword ptr [_fwdPtr+556]
.globl _f_mxd32Message
_f_mxd32Message: jmp dword ptr [_fwdPtr+560]
.globl _f_sndPlaySoundA
_f_sndPlaySoundA: jmp dword ptr [_fwdPtr+564]
.globl _f_sndPlaySoundW
_f_sndPlaySoundW: jmp dword ptr [_fwdPtr+568]
.globl _f_tid32Message
_f_tid32Message: jmp dword ptr [_fwdPtr+572]
.globl _f_timeBeginPeriod
_f_timeBeginPeriod: jmp dword ptr [_fwdPtr+576]
.globl _f_timeEndPeriod
_f_timeEndPeriod: jmp dword ptr [_fwdPtr+580]
.globl _f_timeGetDevCaps
_f_timeGetDevCaps: jmp dword ptr [_fwdPtr+584]
.globl _f_timeGetSystemTime
_f_timeGetSystemTime: jmp dword ptr [_fwdPtr+588]
.globl _f_timeGetTime
_f_timeGetTime: jmp dword ptr [_fwdPtr+592]
.globl _f_timeKillEvent
_f_timeKillEvent: jmp dword ptr [_fwdPtr+596]
.globl _f_timeSetEvent
_f_timeSetEvent: jmp dword ptr [_fwdPtr+600]
.globl _f_waveInAddBuffer
_f_waveInAddBuffer: jmp dword ptr [_fwdPtr+604]
.globl _f_waveInClose
_f_waveInClose: jmp dword ptr [_fwdPtr+608]
.globl _f_waveInGetDevCapsA
_f_waveInGetDevCapsA: jmp dword ptr [_fwdPtr+612]
.globl _f_waveInGetDevCapsW
_f_waveInGetDevCapsW: jmp dword ptr [_fwdPtr+616]
.globl _f_waveInGetErrorTextA
_f_waveInGetErrorTextA: jmp dword ptr [_fwdPtr+620]
.globl _f_waveInGetErrorTextW
_f_waveInGetErrorTextW: jmp dword ptr [_fwdPtr+624]
.globl _f_waveInGetID
_f_waveInGetID: jmp dword ptr [_fwdPtr+628]
.globl _f_waveInGetNumDevs
_f_waveInGetNumDevs: jmp dword ptr [_fwdPtr+632]
.globl _f_waveInGetPosition
_f_waveInGetPosition: jmp dword ptr [_fwdPtr+636]
.globl _f_waveInMessage
_f_waveInMessage: jmp dword ptr [_fwdPtr+640]
.globl _f_waveInOpen
_f_waveInOpen: jmp dword ptr [_fwdPtr+644]
.globl _f_waveInPrepareHeader
_f_waveInPrepareHeader: jmp dword ptr [_fwdPtr+648]
.globl _f_waveInReset
_f_waveInReset: jmp dword ptr [_fwdPtr+652]
.globl _f_waveInStart
_f_waveInStart: jmp dword ptr [_fwdPtr+656]
.globl _f_waveInStop
_f_waveInStop: jmp dword ptr [_fwdPtr+660]
.globl _f_waveInUnprepareHeader
_f_waveInUnprepareHeader: jmp dword ptr [_fwdPtr+664]
.globl _f_waveOutBreakLoop
_f_waveOutBreakLoop: jmp dword ptr [_fwdPtr+668]
.globl _f_waveOutClose
_f_waveOutClose: jmp dword ptr [_fwdPtr+672]
.globl _f_waveOutGetDevCapsA
_f_waveOutGetDevCapsA: jmp dword ptr [_fwdPtr+676]
.globl _f_waveOutGetDevCapsW
_f_waveOutGetDevCapsW: jmp dword ptr [_fwdPtr+680]
.globl _f_waveOutGetErrorTextA
_f_waveOutGetErrorTextA: jmp dword ptr [_fwdPtr+684]
.globl _f_waveOutGetErrorTextW
_f_waveOutGetErrorTextW: jmp dword ptr [_fwdPtr+688]
.globl _f_waveOutGetID
_f_waveOutGetID: jmp dword ptr [_fwdPtr+692]
.globl _f_waveOutGetNumDevs
_f_waveOutGetNumDevs: jmp dword ptr [_fwdPtr+696]
.globl _f_waveOutGetPitch
_f_waveOutGetPitch: jmp dword ptr [_fwdPtr+700]
.globl _f_waveOutGetPlaybackRate
_f_waveOutGetPlaybackRate: jmp dword ptr [_fwdPtr+704]
.globl _f_waveOutGetPosition
_f_waveOutGetPosition: jmp dword ptr [_fwdPtr+708]
.globl _f_waveOutGetVolume
_f_waveOutGetVolume: jmp dword ptr [_fwdPtr+712]
.globl _f_waveOutMessage
_f_waveOutMessage: jmp dword ptr [_fwdPtr+716]
.globl _f_waveOutOpen
_f_waveOutOpen: jmp dword ptr [_fwdPtr+720]
.globl _f_waveOutPause
_f_waveOutPause: jmp dword ptr [_fwdPtr+724]
.globl _f_waveOutPrepareHeader
_f_waveOutPrepareHeader: jmp dword ptr [_fwdPtr+728]
.globl _f_waveOutReset
_f_waveOutReset: jmp dword ptr [_fwdPtr+732]
.globl _f_waveOutRestart
_f_waveOutRestart: jmp dword ptr [_fwdPtr+736]
.globl _f_waveOutSetPitch
_f_waveOutSetPitch: jmp dword ptr [_fwdPtr+740]
.globl _f_waveOutSetPlaybackRate
_f_waveOutSetPlaybackRate: jmp dword ptr [_fwdPtr+744]
.globl _f_waveOutSetVolume
_f_waveOutSetVolume: jmp dword ptr [_fwdPtr+748]
.globl _f_waveOutUnprepareHeader
_f_waveOutUnprepareHeader: jmp dword ptr [_fwdPtr+752]
.globl _f_waveOutWrite
_f_waveOutWrite: jmp dword ptr [_fwdPtr+756]
.globl _f_wid32Message
_f_wid32Message: jmp dword ptr [_fwdPtr+760]
.globl _f_winmmDbgOut
_f_winmmDbgOut: jmp dword ptr [_fwdPtr+764]
.globl _f_winmmSetDebugLevel
_f_winmmSetDebugLevel: jmp dword ptr [_fwdPtr+768]
.globl _f_wod32Message
_f_wod32Message: jmp dword ptr [_fwdPtr+772]
.bss
.globl _fwdPtr
.align 4
_fwdPtr: .space 776
