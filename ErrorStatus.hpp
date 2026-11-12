#pragma once

#include <string>
#include "simstruc.h"

/**
 * ssSetErrorStatus() stores the pointer WITHOUT copying the text — the
 * message must stay valid after the callback returns (this is also why
 * Parameters.hpp/IO.hpp keep persistent errorMessage* buffers). Passing
 * c_str() of a local std::string or what() of a caught exception leaves a
 * dangling pointer, and Simulink prints heap garbage instead of the
 * message. Build dynamic error messages through this helper so they are
 * stored in persistent memory.
 */
inline void setPersistentErrorStatus(SimStruct *S, const std::string &message)
{
    static std::string persistentErrorMessage;
    persistentErrorMessage = message;
    ssSetErrorStatus(S, persistentErrorMessage.c_str());
}
