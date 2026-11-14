/* Fonctions que le jeu peut appeler mais qui n'ont pas de sens hors d'une PS4 : PSVR, caméra,
 * PSN, réseau en ligne, Remote Play, partage, second écran, boîtes de dialogue système, DLC à
 * télécharger, sauvegarde de secours. Chacune répond comme une PS4 sans l'accessoire, hors ligne
 * ou non connectée au PSN : le jeu sait déjà gérer ces cas.
 *
 * Préparé par Crowbar (« Préparer un portage », WipEout Omega Collection) : chaque fonction est
 * signalée dans le journal à son premier appel. Les codes d'erreur sont des « pas d'appareil » /
 * « hors ligne » / « non connecté » génériques : à ajuster si un jeu attend un code précis. */
#include "runtime.h"
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define UNAVAILABLE_NODEV     ((int32_t)0x80020013) /* errno ENODEV : pas d'appareil */
#define UNAVAILABLE_OFFLINE   ((int32_t)0x80020032) /* errno ENETDOWN : hors ligne */
#define UNAVAILABLE_SIGNEDOUT ((int32_t)0x80550006) /* non connecté au PSN */

/* Signale une fonction à son premier appel (de quoi savoir ce que le jeu demande vraiment). */
static void first_call(const char *name, int *seen, int32_t result) {
    if (__atomic_exchange_n(seen, 1, __ATOMIC_RELAXED)) return;
    fprintf(stderr, "Unavailable: %s -> %s\n", name, result == 0 ? "OK" : "not available");
}

static int32_t ABI u_sceHmdInitialize(void) { static int seen; first_call("sceHmdInitialize", &seen, 0); return 0; }
static int32_t ABI u_sceHmdInitialize315(void) { static int seen; first_call("sceHmdInitialize315", &seen, 0); return 0; }
static int32_t ABI u_sceHmdTerminate(void) { static int seen; first_call("sceHmdTerminate", &seen, 0); return 0; }
static int32_t ABI u_sceHmdClose(void) { static int seen; first_call("sceHmdClose", &seen, 0); return 0; }
static int32_t ABI u_sceHmdReprojectionFinalize(void) { static int seen; first_call("sceHmdReprojectionFinalize", &seen, 0); return 0; }
static int32_t ABI u_sceHmdReprojectionStop(void) { static int seen; first_call("sceHmdReprojectionStop", &seen, 0); return 0; }
static int32_t ABI u_sceHmdReprojectionUnsetDisplayBuffers(void) { static int seen; first_call("sceHmdReprojectionUnsetDisplayBuffers", &seen, 0); return 0; }
static int32_t ABI u_sceHmdReprojectionSetOutputMinColor(void) { static int seen; first_call("sceHmdReprojectionSetOutputMinColor", &seen, 0); return 0; }
static int32_t ABI u_sceHmdOpen(void) { static int seen; first_call("sceHmdOpen", &seen, UNAVAILABLE_NODEV); return UNAVAILABLE_NODEV; }
static int32_t ABI u_sceHmdGetDeviceInformation(void) { static int seen; first_call("sceHmdGetDeviceInformation", &seen, UNAVAILABLE_NODEV); return UNAVAILABLE_NODEV; }
static int32_t ABI u_sceHmdGetDeviceInformationByHandle(void) { static int seen; first_call("sceHmdGetDeviceInformationByHandle", &seen, UNAVAILABLE_NODEV); return UNAVAILABLE_NODEV; }
static int32_t ABI u_sceHmdGetFieldOfView(void) { static int seen; first_call("sceHmdGetFieldOfView", &seen, UNAVAILABLE_NODEV); return UNAVAILABLE_NODEV; }
static int32_t ABI u_sceHmdReprojectionInitialize(void) { static int seen; first_call("sceHmdReprojectionInitialize", &seen, UNAVAILABLE_NODEV); return UNAVAILABLE_NODEV; }
static int32_t ABI u_sceHmdReprojectionStart(void) { static int seen; first_call("sceHmdReprojectionStart", &seen, UNAVAILABLE_NODEV); return UNAVAILABLE_NODEV; }
static int32_t ABI u_sceHmdReprojectionSetDisplayBuffers(void) { static int seen; first_call("sceHmdReprojectionSetDisplayBuffers", &seen, UNAVAILABLE_NODEV); return UNAVAILABLE_NODEV; }
static int32_t ABI u_sceHmdReprojectionQueryOnionBuffSize(void) { static int seen; first_call("sceHmdReprojectionQueryOnionBuffSize", &seen, UNAVAILABLE_NODEV); return UNAVAILABLE_NODEV; }
static int32_t ABI u_sceHmdReprojectionQueryOnionBuffAlign(void) { static int seen; first_call("sceHmdReprojectionQueryOnionBuffAlign", &seen, UNAVAILABLE_NODEV); return UNAVAILABLE_NODEV; }
static int32_t ABI u_sceHmdReprojectionQueryGarlicBuffSize(void) { static int seen; first_call("sceHmdReprojectionQueryGarlicBuffSize", &seen, UNAVAILABLE_NODEV); return UNAVAILABLE_NODEV; }
static int32_t ABI u_sceHmdReprojectionQueryGarlicBuffAlign(void) { static int seen; first_call("sceHmdReprojectionQueryGarlicBuffAlign", &seen, UNAVAILABLE_NODEV); return UNAVAILABLE_NODEV; }
static int32_t ABI u_sceHmdSetupDialogInitialize(void) { static int seen; first_call("sceHmdSetupDialogInitialize", &seen, 0); return 0; }
static int32_t ABI u_sceHmdSetupDialogTerminate(void) { static int seen; first_call("sceHmdSetupDialogTerminate", &seen, 0); return 0; }
static int32_t ABI u_sceHmdSetupDialogClose(void) { static int seen; first_call("sceHmdSetupDialogClose", &seen, 0); return 0; }
static int32_t ABI u_sceHmdSetupDialogUpdateStatus(void) { static int seen; first_call("sceHmdSetupDialogUpdateStatus", &seen, 0); return 0; } /* statut « aucun » */
static int32_t ABI u_sceHmdSetupDialogOpen(void) { static int seen; first_call("sceHmdSetupDialogOpen", &seen, UNAVAILABLE_NODEV); return UNAVAILABLE_NODEV; }
static int32_t ABI u_sceHmdSetupDialogGetResult(void) { static int seen; first_call("sceHmdSetupDialogGetResult", &seen, UNAVAILABLE_NODEV); return UNAVAILABLE_NODEV; }
static int32_t ABI u_sceVrTrackerTerm(void) { static int seen; first_call("sceVrTrackerTerm", &seen, 0); return 0; }
static int32_t ABI u_sceVrTrackerUnregisterDevice(void) { static int seen; first_call("sceVrTrackerUnregisterDevice", &seen, 0); return 0; }
static int32_t ABI u_sceVrTrackerInit(void) { static int seen; first_call("sceVrTrackerInit", &seen, UNAVAILABLE_NODEV); return UNAVAILABLE_NODEV; }
static int32_t ABI u_sceVrTrackerQueryMemory(void) { static int seen; first_call("sceVrTrackerQueryMemory", &seen, UNAVAILABLE_NODEV); return UNAVAILABLE_NODEV; }
static int32_t ABI u_sceVrTrackerRegisterDevice(void) { static int seen; first_call("sceVrTrackerRegisterDevice", &seen, UNAVAILABLE_NODEV); return UNAVAILABLE_NODEV; }
static int32_t ABI u_sceVrTrackerGpuSubmit(void) { static int seen; first_call("sceVrTrackerGpuSubmit", &seen, UNAVAILABLE_NODEV); return UNAVAILABLE_NODEV; }
static int32_t ABI u_sceVrTrackerGpuWaitAndCpuProcess(void) { static int seen; first_call("sceVrTrackerGpuWaitAndCpuProcess", &seen, UNAVAILABLE_NODEV); return UNAVAILABLE_NODEV; }
static int32_t ABI u_sceVrTrackerGetResult(void) { static int seen; first_call("sceVrTrackerGetResult", &seen, UNAVAILABLE_NODEV); return UNAVAILABLE_NODEV; }
static int32_t ABI u_sceVrTrackerUpdateMotionSensorData(void) { static int seen; first_call("sceVrTrackerUpdateMotionSensorData", &seen, UNAVAILABLE_NODEV); return UNAVAILABLE_NODEV; }
static int32_t ABI u_sceVrTrackerRecalibrate(void) { static int seen; first_call("sceVrTrackerRecalibrate", &seen, UNAVAILABLE_NODEV); return UNAVAILABLE_NODEV; }
static int32_t ABI u_sceVrTrackerGetTime(void) { static int seen; first_call("sceVrTrackerGetTime", &seen, UNAVAILABLE_NODEV); return UNAVAILABLE_NODEV; }
static int32_t ABI u_sceVrTrackerGetPlayAreaWarningInfo(void) { static int seen; first_call("sceVrTrackerGetPlayAreaWarningInfo", &seen, UNAVAILABLE_NODEV); return UNAVAILABLE_NODEV; }
static int32_t ABI u_sceCameraIsAttached(void) { static int seen; first_call("sceCameraIsAttached", &seen, 0); return 0; } /* 0 : pas branchée */
static int32_t ABI u_sceCameraClose(void) { static int seen; first_call("sceCameraClose", &seen, 0); return 0; }
static int32_t ABI u_sceCameraStop(void) { static int seen; first_call("sceCameraStop", &seen, 0); return 0; }
static int32_t ABI u_sceCameraOpen(void) { static int seen; first_call("sceCameraOpen", &seen, UNAVAILABLE_NODEV); return UNAVAILABLE_NODEV; }
static int32_t ABI u_sceCameraStart(void) { static int seen; first_call("sceCameraStart", &seen, UNAVAILABLE_NODEV); return UNAVAILABLE_NODEV; }
static int32_t ABI u_sceCameraSetConfig(void) { static int seen; first_call("sceCameraSetConfig", &seen, UNAVAILABLE_NODEV); return UNAVAILABLE_NODEV; }
static int32_t ABI u_sceCameraGetFrameData(void) { static int seen; first_call("sceCameraGetFrameData", &seen, UNAVAILABLE_NODEV); return UNAVAILABLE_NODEV; }
static int32_t ABI u_sceCameraSetVideoSync(void) { static int seen; first_call("sceCameraSetVideoSync", &seen, UNAVAILABLE_NODEV); return UNAVAILABLE_NODEV; }
static int32_t ABI u_sceRemoteplayInitialize(void) { static int seen; first_call("sceRemoteplayInitialize", &seen, 0); return 0; }
static int32_t ABI u_sceRemoteplayTerminate(void) { static int seen; first_call("sceRemoteplayTerminate", &seen, 0); return 0; }
static int32_t ABI u_sceRemoteplayGetConnectionStatus(int32_t user, int32_t *status) { static int seen; (void)user; if (status) *status = 0; first_call("sceRemoteplayGetConnectionStatus", &seen, 0); return 0; } /* libSceRemoteplay : aucune session */
static int32_t ABI u_sceShareUtilityTerminate(void) { static int seen; first_call("sceShareUtilityTerminate", &seen, 0); return 0; }
static int32_t ABI u_sceShareUtilityOpenShareMenuDefault(void) { static int seen; first_call("sceShareUtilityOpenShareMenuDefault", &seen, UNAVAILABLE_NODEV); return UNAVAILABLE_NODEV; }
static int32_t ABI u_sceSocialScreenInitialize(void) { static int seen; first_call("sceSocialScreenInitialize", &seen, 0); return 0; }
static int32_t ABI u_sceSocialScreenTerminate(void) { static int seen; first_call("sceSocialScreenTerminate", &seen, 0); return 0; }
static int32_t ABI u_scePlayGoDialogInitialize(void) { static int seen; first_call("scePlayGoDialogInitialize", &seen, 0); return 0; }
static int32_t ABI u_scePlayGoDialogTerminate(void) { static int seen; first_call("scePlayGoDialogTerminate", &seen, 0); return 0; }
static int32_t ABI u_scePlayGoDialogClose(void) { static int seen; first_call("scePlayGoDialogClose", &seen, 0); return 0; }
static int32_t ABI u_scePlayGoDialogUpdateStatus(void) { static int seen; first_call("scePlayGoDialogUpdateStatus", &seen, 0); return 0; } /* statut « aucun » */
static int32_t ABI u_scePlayGoDialogGetStatus(void) { static int seen; first_call("scePlayGoDialogGetStatus", &seen, 0); return 0; } /* statut « aucun » */
static int32_t ABI u_scePlayGoDialogOpen(void) { static int seen; first_call("scePlayGoDialogOpen", &seen, UNAVAILABLE_NODEV); return UNAVAILABLE_NODEV; }
static int32_t ABI u_sceNpCommerceDialogGetResult(void) { static int seen; first_call("sceNpCommerceDialogGetResult", &seen, UNAVAILABLE_NODEV); return UNAVAILABLE_NODEV; }
static int32_t ABI u_sceNpCreateRequest(void) { static int seen; first_call("sceNpCreateRequest", &seen, UNAVAILABLE_SIGNEDOUT); return UNAVAILABLE_SIGNEDOUT; }
static int32_t ABI u_sceNpGetAccountIdA(void) { static int seen; first_call("sceNpGetAccountIdA", &seen, UNAVAILABLE_SIGNEDOUT); return UNAVAILABLE_SIGNEDOUT; }
static int32_t ABI u_sceNpGetAccountCountryA(void) { static int seen; first_call("sceNpGetAccountCountryA", &seen, UNAVAILABLE_SIGNEDOUT); return UNAVAILABLE_SIGNEDOUT; }
static int32_t ABI u_sceNpGetAccountLanguageA(void) { static int seen; first_call("sceNpGetAccountLanguageA", &seen, UNAVAILABLE_SIGNEDOUT); return UNAVAILABLE_SIGNEDOUT; }
static int32_t ABI u_sceNpGetAccountDateOfBirthA(void) { static int seen; first_call("sceNpGetAccountDateOfBirthA", &seen, UNAVAILABLE_SIGNEDOUT); return UNAVAILABLE_SIGNEDOUT; }
static int32_t ABI u_sceHttpSetChunkedTransferEnabled(void) { static int seen; first_call("sceHttpSetChunkedTransferEnabled", &seen, 0); return 0; }
static int32_t ABI u_sceHttpSetResolveTimeOut(void) { static int seen; first_call("sceHttpSetResolveTimeOut", &seen, 0); return 0; }
static int32_t ABI u_sceHttpSetCookieEnabled(void) { static int seen; first_call("sceHttpSetCookieEnabled", &seen, 0); return 0; }
static int32_t ABI u_sceHttpSetSendTimeOut(void) { static int seen; first_call("sceHttpSetSendTimeOut", &seen, 0); return 0; }
static int32_t ABI u_sceHttpSetRecvTimeOut(void) { static int seen; first_call("sceHttpSetRecvTimeOut", &seen, 0); return 0; }
static int32_t ABI u_sceHttpAbortRequest(void) { static int seen; first_call("sceHttpAbortRequest", &seen, 0); return 0; }
static int32_t ABI u_sceHttpsSetSslCallback(void) { static int seen; first_call("sceHttpsSetSslCallback", &seen, 0); return 0; }
static int32_t ABI u_sceHttpGetAllResponseHeaders(void) { static int seen; first_call("sceHttpGetAllResponseHeaders", &seen, UNAVAILABLE_OFFLINE); return UNAVAILABLE_OFFLINE; }
static int32_t ABI u_sceNetShowNetstat(void) { static int seen; first_call("sceNetShowNetstat", &seen, 0); return 0; }
static int32_t ABI u_sceNetGetMacAddress(void) { static int seen; first_call("sceNetGetMacAddress", &seen, UNAVAILABLE_OFFLINE); return UNAVAILABLE_OFFLINE; }
static int32_t ABI u_sceNetResolverGetError(void) { static int seen; first_call("sceNetResolverGetError", &seen, UNAVAILABLE_OFFLINE); return UNAVAILABLE_OFFLINE; }
static int32_t ABI u_sceNetGetpeername(void) { static int seen; first_call("sceNetGetpeername", &seen, UNAVAILABLE_OFFLINE); return UNAVAILABLE_OFFLINE; }
static int32_t ABI u_sceNetEtherNtostr(void) { static int seen; first_call("sceNetEtherNtostr", &seen, UNAVAILABLE_OFFLINE); return UNAVAILABLE_OFFLINE; }
static int32_t ABI u_sceNetCtlGetResult(void) { static int seen; first_call("sceNetCtlGetResult", &seen, UNAVAILABLE_OFFLINE); return UNAVAILABLE_OFFLINE; }
static int32_t ABI u_sceSslGetSerialNumber(void) { static int seen; first_call("sceSslGetSerialNumber", &seen, UNAVAILABLE_OFFLINE); return UNAVAILABLE_OFFLINE; }
static int32_t ABI u_sceAppContentAddcontEnqueueDownload(void) { static int seen; first_call("sceAppContentAddcontEnqueueDownload", &seen, UNAVAILABLE_NODEV); return UNAVAILABLE_NODEV; }
static int32_t ABI u_sceAppContentGetEntitlementKey(void) { static int seen; first_call("sceAppContentGetEntitlementKey", &seen, UNAVAILABLE_NODEV); return UNAVAILABLE_NODEV; }
static int32_t ABI u_sceSaveDataCheckBackupData(void) { static int seen; first_call("sceSaveDataCheckBackupData", &seen, UNAVAILABLE_NODEV); return UNAVAILABLE_NODEV; }
static int32_t ABI u_sceSaveDataRestoreBackupData(void) { static int seen; first_call("sceSaveDataRestoreBackupData", &seen, UNAVAILABLE_NODEV); return UNAVAILABLE_NODEV; }
static int32_t ABI u_sceAjmMemoryUnregister(void) { static int seen; first_call("sceAjmMemoryUnregister", &seen, 0); return 0; }

static const RuntimeExport exports[] = {
    {"sceHmdInitialize", u_sceHmdInitialize},
    {"sceHmdInitialize315", u_sceHmdInitialize315},
    {"sceHmdTerminate", u_sceHmdTerminate},
    {"sceHmdClose", u_sceHmdClose},
    {"sceHmdReprojectionFinalize", u_sceHmdReprojectionFinalize},
    {"sceHmdReprojectionStop", u_sceHmdReprojectionStop},
    {"sceHmdReprojectionUnsetDisplayBuffers", u_sceHmdReprojectionUnsetDisplayBuffers},
    {"sceHmdReprojectionSetOutputMinColor", u_sceHmdReprojectionSetOutputMinColor},
    {"sceHmdOpen", u_sceHmdOpen},
    {"sceHmdGetDeviceInformation", u_sceHmdGetDeviceInformation},
    {"sceHmdGetDeviceInformationByHandle", u_sceHmdGetDeviceInformationByHandle},
    {"sceHmdGetFieldOfView", u_sceHmdGetFieldOfView},
    {"sceHmdReprojectionInitialize", u_sceHmdReprojectionInitialize},
    {"sceHmdReprojectionStart", u_sceHmdReprojectionStart},
    {"sceHmdReprojectionSetDisplayBuffers", u_sceHmdReprojectionSetDisplayBuffers},
    {"sceHmdReprojectionQueryOnionBuffSize", u_sceHmdReprojectionQueryOnionBuffSize},
    {"sceHmdReprojectionQueryOnionBuffAlign", u_sceHmdReprojectionQueryOnionBuffAlign},
    {"sceHmdReprojectionQueryGarlicBuffSize", u_sceHmdReprojectionQueryGarlicBuffSize},
    {"sceHmdReprojectionQueryGarlicBuffAlign", u_sceHmdReprojectionQueryGarlicBuffAlign},
    {"sceHmdSetupDialogInitialize", u_sceHmdSetupDialogInitialize},
    {"sceHmdSetupDialogTerminate", u_sceHmdSetupDialogTerminate},
    {"sceHmdSetupDialogClose", u_sceHmdSetupDialogClose},
    {"sceHmdSetupDialogUpdateStatus", u_sceHmdSetupDialogUpdateStatus},
    {"sceHmdSetupDialogOpen", u_sceHmdSetupDialogOpen},
    {"sceHmdSetupDialogGetResult", u_sceHmdSetupDialogGetResult},
    {"sceVrTrackerTerm", u_sceVrTrackerTerm},
    {"sceVrTrackerUnregisterDevice", u_sceVrTrackerUnregisterDevice},
    {"sceVrTrackerInit", u_sceVrTrackerInit},
    {"sceVrTrackerQueryMemory", u_sceVrTrackerQueryMemory},
    {"sceVrTrackerRegisterDevice", u_sceVrTrackerRegisterDevice},
    {"sceVrTrackerGpuSubmit", u_sceVrTrackerGpuSubmit},
    {"sceVrTrackerGpuWaitAndCpuProcess", u_sceVrTrackerGpuWaitAndCpuProcess},
    {"sceVrTrackerGetResult", u_sceVrTrackerGetResult},
    {"sceVrTrackerUpdateMotionSensorData", u_sceVrTrackerUpdateMotionSensorData},
    {"sceVrTrackerRecalibrate", u_sceVrTrackerRecalibrate},
    {"sceVrTrackerGetTime", u_sceVrTrackerGetTime},
    {"sceVrTrackerGetPlayAreaWarningInfo", u_sceVrTrackerGetPlayAreaWarningInfo},
    {"sceCameraIsAttached", u_sceCameraIsAttached},
    {"sceCameraClose", u_sceCameraClose},
    {"sceCameraStop", u_sceCameraStop},
    {"sceCameraOpen", u_sceCameraOpen},
    {"sceCameraStart", u_sceCameraStart},
    {"sceCameraSetConfig", u_sceCameraSetConfig},
    {"sceCameraGetFrameData", u_sceCameraGetFrameData},
    {"sceCameraSetVideoSync", u_sceCameraSetVideoSync},
    {"sceRemoteplayInitialize", u_sceRemoteplayInitialize},
    {"sceRemoteplayTerminate", u_sceRemoteplayTerminate},
    {"sceRemoteplayGetConnectionStatus", u_sceRemoteplayGetConnectionStatus},
    {"sceShareUtilityTerminate", u_sceShareUtilityTerminate},
    {"sceShareUtilityOpenShareMenuDefault", u_sceShareUtilityOpenShareMenuDefault},
    {"sceSocialScreenInitialize", u_sceSocialScreenInitialize},
    {"sceSocialScreenTerminate", u_sceSocialScreenTerminate},
    {"scePlayGoDialogInitialize", u_scePlayGoDialogInitialize},
    {"scePlayGoDialogTerminate", u_scePlayGoDialogTerminate},
    {"scePlayGoDialogClose", u_scePlayGoDialogClose},
    {"scePlayGoDialogUpdateStatus", u_scePlayGoDialogUpdateStatus},
    {"scePlayGoDialogGetStatus", u_scePlayGoDialogGetStatus},
    {"scePlayGoDialogOpen", u_scePlayGoDialogOpen},
    {"sceNpCommerceDialogGetResult", u_sceNpCommerceDialogGetResult},
    {"sceNpCreateRequest", u_sceNpCreateRequest},
    {"sceNpGetAccountIdA", u_sceNpGetAccountIdA},
    {"sceNpGetAccountCountryA", u_sceNpGetAccountCountryA},
    {"sceNpGetAccountLanguageA", u_sceNpGetAccountLanguageA},
    {"sceNpGetAccountDateOfBirthA", u_sceNpGetAccountDateOfBirthA},
    {"sceHttpSetChunkedTransferEnabled", u_sceHttpSetChunkedTransferEnabled},
    {"sceHttpSetResolveTimeOut", u_sceHttpSetResolveTimeOut},
    {"sceHttpSetCookieEnabled", u_sceHttpSetCookieEnabled},
    {"sceHttpSetSendTimeOut", u_sceHttpSetSendTimeOut},
    {"sceHttpSetRecvTimeOut", u_sceHttpSetRecvTimeOut},
    {"sceHttpAbortRequest", u_sceHttpAbortRequest},
    {"sceHttpsSetSslCallback", u_sceHttpsSetSslCallback},
    {"sceHttpGetAllResponseHeaders", u_sceHttpGetAllResponseHeaders},
    {"sceNetShowNetstat", u_sceNetShowNetstat},
    {"sceNetGetMacAddress", u_sceNetGetMacAddress},
    {"sceNetResolverGetError", u_sceNetResolverGetError},
    {"sceNetGetpeername", u_sceNetGetpeername},
    {"sceNetEtherNtostr", u_sceNetEtherNtostr},
    {"sceNetCtlGetResult", u_sceNetCtlGetResult},
    {"sceSslGetSerialNumber", u_sceSslGetSerialNumber},
    {"sceAppContentAddcontEnqueueDownload", u_sceAppContentAddcontEnqueueDownload},
    {"sceAppContentGetEntitlementKey", u_sceAppContentGetEntitlementKey},
    {"sceSaveDataCheckBackupData", u_sceSaveDataCheckBackupData},
    {"sceSaveDataRestoreBackupData", u_sceSaveDataRestoreBackupData},
    {"sceAjmMemoryUnregister", u_sceAjmMemoryUnregister},
};
uintptr_t runtime_unavailable_resolve(const char *name) { return RUNTIME_LOOKUP(exports, name); }
