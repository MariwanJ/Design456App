local vendor = "%{wks.location}/frtk/vendor/"

-- All 3rd party include directories relative to root folder (solution directory)
IncludeDir = {}
IncludeDir["GLFW"]            = vendor .. "glfw/include"
IncludeDir["Glad"]            = vendor .. "Glad/include"
IncludeDir["imGui"]           = vendor .. "imGui/src"
IncludeDir["ImGuizmo"]        = vendor .. "ImGuizmo/src"
IncludeDir["spdlog"]          = vendor .. "spdlog/include"
IncludeDir["yaml_cpp"]        = vendor .. "yaml-cpp/include"
IncludeDir["glm"]             = vendor .. "glm"
IncludeDir["OpenMesh"]        = vendor .. "OpenMesh/src"
IncludeDir["objloader"]       = vendor .. "objloader/src"
IncludeDir["freetype"]        = vendor .. "freetype/include"
IncludeDir["nanovg"]          = vendor .. "nanovg/src"
IncludeDir["tinyfiledialogs"] = vendor .. "tinyfiledialogs/src"
IncludeDir["instrumentation"] = vendor .. "instrumentation"

workspace "Design456App"
    architecture "x64"
    startproject "Design456App"
    multiprocessorcompile "on"
    staticruntime "on"

    configurations { "Debug", "Release" }

    -- Defines that frtk and the app must agree on
    defines {
        "IMGUI_DEFINE_MATH_OPERATORS",
        "GLM_ENABLE_EXPERIMENTAL",
        "_USE_MATH_DEFINES",
        "_CRT_SECURE_NO_WARNINGS",
        "_SILENCE_ALL_MS_EXT_DEPRECATION_WARNINGS",

        "FRTK_ENABLE_ASSERTS",
        "FR_BUILD_STATIC",
        "YAML_CPP_STATIC_DEFINE",
        "SPDLOG_COMPILED_LIB",
        "OM_STATIC_BUILD",
    }

    filter "configurations:Debug"
        defines "FR_DEBUG"
    filter "configurations:Release"
        defines "FR_RELEASE"
    filter {}

group ""
    include "frtk"
    include "Design456App"