#include "IrSdkCommand.h"

#ifdef _WIN32
#include "irsdk/irsdk_defines.h"

void NodeIrSdk::broadcastCmd(int cmd, int var1, int var2)
{
        static const UINT msgId = RegisterWindowMessage(IRSDK_BROADCASTMSGNAME);

        if (msgId && cmd >= 0 && cmd < irsdk_BroadcastLast)
        {
                SendNotifyMessage(HWND_BROADCAST, msgId, MAKELONG(cmd, var1), var2);
        }
}

void NodeIrSdk::broadcastCmd(int cmd, int var1, int var2, int var3)
{
        broadcastCmd(cmd, var1, MAKELONG(var2, var3));
}
#endif
