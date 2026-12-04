#pragma once
#include <string>
#include <vector>
#include <optional>
#include "simstruc.h"

// Templated helper function to extract S-function parameters.
// Returns std::nullopt on any error instead of a caller-provided default.
template <typename T>
std::optional<T> extractSFunctionParameter(SimStruct *S, int paramIndex);

/**
 * MATLAB requires error messages to be in persistent memory.
 * Since logically, only one error message can be active at any one time,
 * we store it in this variable.
 */
std::string errorMessageParameters;

// Specialization for std::string
#if defined(MATLAB_MEX_FILE)
template <>
std::optional<std::string> extractSFunctionParameter<std::string>(SimStruct *S, int paramIndex)
{
    // Check if the number of configured parameters is sufficient
    if (ssGetNumSFcnParams(S) <= paramIndex)
    {
        errorMessageParameters =
            "Insufficient number of parameters set via ssSetNumSFcnParams().\n"
            "Expected at least " +
            std::to_string(paramIndex + 1) +
            ", but got " + std::to_string(ssGetNumSFcnParams(S));
        ssSetErrorStatus(S, errorMessageParameters.c_str());
        return std::nullopt;
    }
    // Get parameter
    const mxArray *param = ssGetSFcnParam(S, paramIndex);
    if (param == nullptr)
    {
        errorMessageParameters = "Parameter at index " + std::to_string(paramIndex) + " is null (not set?)";
        ssSetErrorStatus(S, errorMessageParameters.c_str());
        return std::nullopt;
    }
    if (!mxIsChar(param))
    {
        errorMessageParameters = "Parameter at index " + std::to_string(paramIndex) + " is not a string but " + mxGetClassName(param);
        ssSetErrorStatus(S, errorMessageParameters.c_str());
        return std::nullopt;
    }

    // Get string length and allocate buffer
    const char *pCharArray = mxArrayToString(param);
    if (pCharArray == nullptr)
    {
        errorMessageParameters = "Failed to convert parameter at index " + std::to_string(paramIndex) + " to string";
        ssSetErrorStatus(S, errorMessageParameters.c_str());
        return std::nullopt;
    }

    std::string result(pCharArray);
    // Free temporary buffer
    mxFree((void *)pCharArray);
    return result;
}
#endif

// Specialization for int
template <>
std::optional<int> extractSFunctionParameter<int>(SimStruct *S, int paramIndex)
{
    // Check if the number of configured parameters is sufficient
    if (ssGetNumSFcnParams(S) <= paramIndex)
    {
        errorMessageParameters =
            "Insufficient number of parameters set via ssSetNumSFcnParams().\n"
            "Expected at least " +
            std::to_string(paramIndex + 1) +
            ", but got " + std::to_string(ssGetNumSFcnParams(S));
        ssSetErrorStatus(S, errorMessageParameters.c_str());
        return std::nullopt;
    }
    const mxArray *param = ssGetSFcnParam(S, paramIndex);
    if (param == nullptr)
    {
        errorMessageParameters = "Parameter at index " + std::to_string(paramIndex) + " is null (not set?)";
        ssSetErrorStatus(S, errorMessageParameters.c_str());
        return std::nullopt;
    }
    if (!mxIsNumeric(param) || mxGetNumberOfElements(param) != 1)
    {
        if (!mxIsNumeric(param))
        {
            errorMessageParameters = "Parameter at index " + std::to_string(paramIndex) + " is not numeric but " + mxGetClassName(param);
            ssSetErrorStatus(S, errorMessageParameters.c_str());
            return std::nullopt;
        }
        if (mxGetNumberOfElements(param) != 1)
        {
            errorMessageParameters = "Parameter at index " + std::to_string(paramIndex) + " must be a scalar (1 element) but has " + std::to_string(mxGetNumberOfElements(param));
            ssSetErrorStatus(S, errorMessageParameters.c_str());
            return std::nullopt;
        }
    }
    return static_cast<int>(mxGetScalar(param));
}

// Specialization for double
template <>
std::optional<double> extractSFunctionParameter<double>(SimStruct *S, int paramIndex)
{
    if (ssGetNumSFcnParams(S) <= paramIndex)
    {
        errorMessageParameters =
            "Insufficient number of parameters set via ssSetNumSFcnParams().\n"
            "Expected at least " +
            std::to_string(paramIndex + 1) +
            ", but got " + std::to_string(ssGetNumSFcnParams(S));
        ssSetErrorStatus(S, errorMessageParameters.c_str());
        return std::nullopt;
    }
    const mxArray *param = ssGetSFcnParam(S, paramIndex);
    if (param == nullptr)
    {
        errorMessageParameters = "Parameter at index " + std::to_string(paramIndex) + " is null (not set?)";
        ssSetErrorStatus(S, errorMessageParameters.c_str());
        return std::nullopt;
    }
    if (!mxIsNumeric(param) || mxGetNumberOfElements(param) != 1)
    {
        if (!mxIsNumeric(param))
        {
            errorMessageParameters = "Parameter at index " + std::to_string(paramIndex) + " is not numeric but " + mxGetClassName(param);
            ssSetErrorStatus(S, errorMessageParameters.c_str());
            return std::nullopt;
        }
        if (mxGetNumberOfElements(param) != 1)
        {
            errorMessageParameters = "Parameter at index " + std::to_string(paramIndex) + " must be a scalar (1 element) but has " + std::to_string(mxGetNumberOfElements(param));
            ssSetErrorStatus(S, errorMessageParameters.c_str());
            return std::nullopt;
        }
    }
    return mxGetScalar(param);
}

// Specialization for bool
template <>
std::optional<bool> extractSFunctionParameter<bool>(SimStruct *S, int paramIndex)
{
    if (ssGetNumSFcnParams(S) <= paramIndex)
    {
        errorMessageParameters =
            "Insufficient number of parameters set via ssSetNumSFcnParams().\n"
            "Expected at least " +
            std::to_string(paramIndex + 1) +
            ", but got " + std::to_string(ssGetNumSFcnParams(S));
        ssSetErrorStatus(S, errorMessageParameters.c_str());
        return std::nullopt;
    }
    const mxArray *param = ssGetSFcnParam(S, paramIndex);
    if (param == nullptr)
    {
        errorMessageParameters = "Parameter at index " + std::to_string(paramIndex) + " is null (not set?)";
        ssSetErrorStatus(S, errorMessageParameters.c_str());
        return std::nullopt;
    }
    if (!mxIsNumeric(param) || mxGetNumberOfElements(param) != 1)
    {
        if (!mxIsNumeric(param))
        {
            errorMessageParameters = "Parameter at index " + std::to_string(paramIndex) + " is not numeric but " + mxGetClassName(param);
            ssSetErrorStatus(S, errorMessageParameters.c_str());
            return std::nullopt;
        }
        if (mxGetNumberOfElements(param) != 1)
        {
            errorMessageParameters = "Parameter at index " + std::to_string(paramIndex) + " must be a scalar (1 element) but has " + std::to_string(mxGetNumberOfElements(param));
            ssSetErrorStatus(S, errorMessageParameters.c_str());
            return std::nullopt;
        }
    }
    return static_cast<bool>(mxGetScalar(param));
}

// Specialization for std::vector<int>
template <>
std::optional<std::vector<int>> extractSFunctionParameter<std::vector<int>>(SimStruct *S, int paramIndex)
{
    if (ssGetNumSFcnParams(S) <= paramIndex)
    {
        errorMessageParameters =
            "Insufficient number of parameters set via ssSetNumSFcnParams().\n"
            "Expected at least " +
            std::to_string(paramIndex + 1) +
            ", but got " + std::to_string(ssGetNumSFcnParams(S));
        ssSetErrorStatus(S, errorMessageParameters.c_str());
        return std::nullopt;
    }
    const mxArray *param = ssGetSFcnParam(S, paramIndex);
    if (param == nullptr)
    {
        errorMessageParameters = "Parameter at index " + std::to_string(paramIndex) + " is null (not set?)";
        ssSetErrorStatus(S, errorMessageParameters.c_str());
        return std::nullopt;
    }
    if (!mxIsNumeric(param))
    {
        errorMessageParameters = "Parameter at index " + std::to_string(paramIndex) + " is not a numeric array but " + mxGetClassName(param);
        ssSetErrorStatus(S, errorMessageParameters.c_str());
        return std::nullopt;
    }
    mwSize numElements = mxGetNumberOfElements(param);
    std::vector<int> result;
    result.reserve(numElements);
    const double *data = mxGetPr(param);
    if (data == nullptr)
    {
        errorMessageParameters = "Parameter at index " + std::to_string(paramIndex) + " must be a double array (got " + mxGetClassName(param) + ")";
        ssSetErrorStatus(S, errorMessageParameters.c_str());
        return std::nullopt;
    }
    for (mwSize i = 0; i < numElements; ++i)
    {
        result.push_back(static_cast<int>(data[i]));
    }
    return result;
}

// Specialization for std::vector<double>
template <>
std::optional<std::vector<double>> extractSFunctionParameter<std::vector<double>>(SimStruct *S, int paramIndex)
{
    if (ssGetNumSFcnParams(S) <= paramIndex)
    {
        errorMessageParameters =
            "Insufficient number of parameters set via ssSetNumSFcnParams().\n"
            "Expected at least " +
            std::to_string(paramIndex + 1) +
            ", but got " + std::to_string(ssGetNumSFcnParams(S));
        ssSetErrorStatus(S, errorMessageParameters.c_str());
        return std::nullopt;
    }
    const mxArray *param = ssGetSFcnParam(S, paramIndex);
    if (param == nullptr)
    {
        errorMessageParameters = "Parameter at index " + std::to_string(paramIndex) + " is null (not set?)";
        ssSetErrorStatus(S, errorMessageParameters.c_str());
        return std::nullopt;
    }
    if (!mxIsNumeric(param))
    {
        errorMessageParameters = "Parameter at index " + std::to_string(paramIndex) + " is not a numeric array but " + mxGetClassName(param);
        ssSetErrorStatus(S, errorMessageParameters.c_str());
        return std::nullopt;
    }
    mwSize numElements = mxGetNumberOfElements(param);
    std::vector<double> result;
    result.reserve(numElements);
    const double *data = mxGetPr(param);
    if (data == nullptr)
    {
        errorMessageParameters = "Parameter at index " + std::to_string(paramIndex) + " must be a double array (got " + mxGetClassName(param) + ")";
        ssSetErrorStatus(S, errorMessageParameters.c_str());
        return std::nullopt;
    }
    for (mwSize i = 0; i < numElements; ++i)
    {
        result.push_back(data[i]);
    }
    return result;
}

#if defined(MATLAB_MEX_FILE)
// Specialization for std::vector<std::string>
template <>
std::optional<std::vector<std::string>> extractSFunctionParameter<std::vector<std::string>>(SimStruct *S, int paramIndex)
{
    if (ssGetNumSFcnParams(S) <= paramIndex)
    {
        errorMessageParameters =
            "Insufficient number of parameters set via ssSetNumSFcnParams().\n"
            "Expected at least " +
            std::to_string(paramIndex + 1) +
            ", but got " + std::to_string(ssGetNumSFcnParams(S));
        ssSetErrorStatus(S, errorMessageParameters.c_str());
        return std::nullopt;
    }
    const mxArray *param = ssGetSFcnParam(S, paramIndex);
    if (param == nullptr)
    {
        errorMessageParameters = "Parameter at index " + std::to_string(paramIndex) + " is null (not set?)";
        ssSetErrorStatus(S, errorMessageParameters.c_str());
        return std::nullopt;
    }
    if (!mxIsCell(param))
    {
        errorMessageParameters = "Parameter at index " + std::to_string(paramIndex) + " is not a cell array but " + mxGetClassName(param);
        ssSetErrorStatus(S, errorMessageParameters.c_str());
        return std::nullopt;
    }
    mwSize numElements = mxGetNumberOfElements(param);
    std::vector<std::string> result;
    result.reserve(numElements);
    for (mwSize i = 0; i < numElements; ++i)
    {
        const mxArray *cellElement = mxGetCell(param, i);
        if (cellElement == nullptr || !mxIsChar(cellElement))
        {
            errorMessageParameters = "Cell element " + std::to_string(i) + " in parameter at index " + std::to_string(paramIndex) + " is not a string";
            ssSetErrorStatus(S, errorMessageParameters.c_str());
            return std::nullopt;
        }
        char *nameBuffer = mxArrayToString(cellElement);
        if (nameBuffer == nullptr)
        {
            errorMessageParameters = "Failed to convert cell element " + std::to_string(i) + " to string in parameter at index " + std::to_string(paramIndex);
            ssSetErrorStatus(S, errorMessageParameters.c_str());
            return std::nullopt;
        }
        result.emplace_back(nameBuffer);
        mxFree(nameBuffer);
    }
    return result;
}
#endif

#if defined(MATLAB_MEX_FILE)
std::optional<std::vector<std::vector<std::string>>> extractSFunctionMaskTable(SimStruct *S, int paramIndex)
{
    if (ssGetNumSFcnParams(S) <= paramIndex)
    {
        errorMessageParameters =
            "Insufficient number of parameters set via ssSetNumSFcnParams().\n"
            "Expected at least " +
            std::to_string(paramIndex + 1) +
            ", but got " + std::to_string(ssGetNumSFcnParams(S));
        ssSetErrorStatus(S, errorMessageParameters.c_str());
        return std::nullopt;
    }
    const mxArray *param = ssGetSFcnParam(S, paramIndex);
    if (param == nullptr)
    {
        errorMessageParameters = "Parameter at index " + std::to_string(paramIndex) + " is null (not set?)";
        ssSetErrorStatus(S, errorMessageParameters.c_str());
        return std::nullopt;
    }
    if (!mxIsCell(param))
    {
        errorMessageParameters = "Parameter at index " + std::to_string(paramIndex) + " is not a cell array but " + mxGetClassName(param);
        ssSetErrorStatus(S, errorMessageParameters.c_str());
        return std::nullopt;
    }
    
    const mwSize *dims = mxGetDimensions(param);
    std::vector<std::vector<std::string>> result;
    result.reserve(dims[1]);
    for (mwSize i = 0; i < dims[0]; ++i)
    {
        std::vector<std::string> row;
        for (mwSize j = 0; j < dims[1]; ++j)
        {

            const mxArray *cellElement = mxGetCell(param, i + dims[0] * j);
            // fprintf(stderr, "Reading cell (%d, %d): Type %s\n", (int)i, (int)j, mxGetClassName(cellElement));
            if (cellElement == nullptr || (!mxIsChar(cellElement) && !mxIsDouble(cellElement)))
            {
                errorMessageParameters = "Cell element " + std::to_string(i) + " in parameter at index " + std::to_string(paramIndex) + " is not a string";
                ssSetErrorStatus(S, errorMessageParameters.c_str());
                return std::nullopt;
            }

            
            char *nameBuffer;
            if (mxIsChar(cellElement))
            {
                nameBuffer = mxArrayToString(cellElement);
            }
            else
            {
                // For double elements, convert to string using sprintf
                double value = mxGetScalar(cellElement);
                nameBuffer = (char *)mxCalloc(32, sizeof(char)); // Allocate buffer
                sprintf(nameBuffer, "%f", value);
            }
            if (nameBuffer == nullptr)
            {
                errorMessageParameters = "Failed to convert cell element " + std::to_string(i) + " to string in parameter at index " + std::to_string(paramIndex);
                ssSetErrorStatus(S, errorMessageParameters.c_str());
                return std::nullopt;
            }
            row.emplace_back(nameBuffer);
            mxFree(nameBuffer);
        }
        result.emplace_back(row);
    }
    return result;
}

// Extract the trailing joint_order / body_names string-cell parameters
// used for URDF name-based joint/body selection. They sit directly after
// the standard parameters, so pass the index of joint_order; body_names is
// expected at firstIndex + 1 and may be nullptr for variants that do not
// use body selection (e.g. mass-only). Empty cell arrays mean "no
// selection". Returns false (and sets the S-function error status) on read
// failure.
inline bool extractSelectionParameters(SimStruct *S, int firstIndex,
                                       std::vector<std::string> *joint_order,
                                       std::vector<std::string> *body_names)
{
    // An empty parameter (e.g. mask value []) means "no selection"; the
    // cell-array extractor below would reject it as a non-cell, so handle
    // empty/non-cell-but-empty inputs here.
    auto extractOne = [&](int idx, std::vector<std::string> *out) -> bool {
        if (ssGetNumSFcnParams(S) > idx)
        {
            const mxArray *param = ssGetSFcnParam(S, idx);
            if (param != nullptr && mxGetNumberOfElements(param) == 0)
            {
                out->clear();
                return true;
            }
            // A char vector is accepted as a ';'-separated name list, matching
            // the .slx mask behavior where users may type 'a;b;c' directly.
            if (param != nullptr && mxIsChar(param))
            {
                char *str = mxArrayToString(param);
                if (str == nullptr)
                    return false;
                out->clear();
                std::string s(str);
                mxFree(str);
                size_t pos = 0;
                while (pos <= s.size())
                {
                    size_t sep = s.find(';', pos);
                    std::string name = s.substr(pos, sep == std::string::npos ? sep : sep - pos);
                    size_t b = name.find_first_not_of(" \t\r\n");
                    size_t e = name.find_last_not_of(" \t\r\n");
                    if (b != std::string::npos)
                        out->push_back(name.substr(b, e - b + 1));
                    if (sep == std::string::npos)
                        break;
                    pos = sep + 1;
                }
                return true;
            }
        }
        auto v = extractSFunctionParameter<std::vector<std::string>>(S, idx);
        if (!v.has_value())
            return false;
        *out = v.value();
        return true;
    };
    if (!extractOne(firstIndex, joint_order) ||
        (body_names != nullptr &&
         !extractOne(firstIndex + 1, body_names)))
    {
        ssSetErrorStatus(S, "Cannot read joint_order/body_names parameters");
        return false;
    }
    return true;
}
#endif
