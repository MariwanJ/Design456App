project "frtk"
    kind "StaticLib"
    language "C"
    cppdialect "C++17"
    staticruntime "on"

    local cwd = os.getcwd()
    project_root = cwd:gsub("/[^/]+$", "")  -- removes the last path component

    targetdir ("../bin/")
    objdir ("../bin_obj/")

    files {
        "src/**.h",
        "src/**.cpp",
        "src/**.cxx",
        "src/**.c",
        "vendor/**.h",
        "vendor/**.cpp",
        "vendor/**.cxx",
        "vendor/**.c"
    }

    includedirs {
        "src",
        "%{IncludeDir.GLFW}",
        "%{IncludeDir.Glad}",
        "%{IncludeDir.imGui}",
        "%{IncludeDir.spdlog}",
        "%{IncludeDir.ImGuizmo}",
        "%{IncludeDir.glm}",
        "%{IncludeDir.OpenMesh}",
        "%{IncludeDir.objloader}",
        "%{IncludeDir.freetype}",
        "%{IncludeDir.nanovg}",
		"%{IncludeDir.tinyfiledialogs}",
        "$(SolutionDir)frtk/vendor/instrumentation"
    }

    defines {
        "IMGUI_DEFINE_MATH_OPERATORS",
        "GLM_ENABLE_EXPERIMENTAL",
        "_SILENCE_ALL_MS_EXT_DEPRECATION_WARNINGS",
        "_CRT_SECURE_NO_WARNINGS",
        "_USE_MATH_DEFINES",
        "GLFW_INCLUDE_NONE",
        "FRTK_ENABLE_ASSERTS"
    }

    libdirs { "../bin/" }

    filter "system:windows"
        systemversion "latest"
        defines {
            "GLFW_EXPOSE_NATIVE_WIN32",
            "FRTK_PLATFORM_WINDOWS",
            "FR_BUILD_STATIC"
        }
        links {
            "opengl32",
            "gdiplus",
            "comctl32",
            "ws2_32",
            "kernel32",
            "user32",
            "gdi32",
            "winspool",
            "shell32",
            "ole32",
            "oleaut32",
            "uuid",
            "comdlg32",
            "advapi32",
            "Glad%{cfg.targetsuffix}",
            "GLFW%{cfg.targetsuffix}",
            "imGui%{cfg.targetsuffix}",
            "ImGuizmo%{cfg.targetsuffix}",
            "objloader%{cfg.targetsuffix}",
            "OpenMesh%{cfg.targetsuffix}",
            "spdlog%{cfg.targetsuffix}",
            "yaml-cpp%{cfg.targetsuffix}",
            "freetype%{cfg.targetsuffix}",
            "nanovg%{cfg.targetsuffix}",
			"tinyfiledialogs%{cfg.targetsuffix}",
        }

    filter {"files:vendor/**"}
        buildoptions { "/W3", "/utf-8" }

    filter {"files:src/**"}
        buildoptions { "/W4", "/utf-8" }

    filter "system:linux"
        defines {
            "GLFW_EXPOSE_NATIVE_X11",
            "FRTK_PLATFORM_LINUX"
        }
        links {
            "GL",
            "dl",
            "pthread",
        }

    filter "configurations:Debug"
        defines "FR_DEBUG"
        runtime "Debug"
        targetsuffix "d"
        symbols "on"
    filter {}
    
    filter "configurations:Release"
        defines "FR_RELEASE"
        runtime "Release"
        optimize "on"
    filter {}

group "Dependencies"
    include "frtk/vendor/GLFW"
    include "frtk/vendor/Glad"
    include "frtk/vendor/imGui"
    include "frtk/vendor/ImGuizmo"
    include "frtk/vendor/spdlog"
    include "frtk/vendor/yaml-cpp"
    include "frtk/vendor/objloader"
    include "frtk/vendor/OpenMesh"
    include "frtk/vendor/freetype"
    include "frtk/vendor/nanovg"
	include "frtk/vendor/tinyfiledialogs"

group ""
    include "frtk"