project "Design456App"
    kind "ConsoleApp"
    language "C++"
    cppdialect "C++17"
    staticruntime "on"

    targetdir "%{wks.location}/bin/"
    objdir "%{wks.location}/bin_obj/"
    debugdir "%{wks.location}/bin/"

    files { "src/**.h", "src/**.cpp" }

    includedirs {
        "src",
        "%{wks.location}/frtk/src",
        "%{IncludeDir.GLFW}",
        "%{IncludeDir.Glad}",
        "%{IncludeDir.imGui}",
        "%{IncludeDir.ImGuizmo}",
        "%{IncludeDir.spdlog}",
        "%{IncludeDir.yaml_cpp}",
        "%{IncludeDir.glm}",
        "%{IncludeDir.OpenMesh}",
        "%{IncludeDir.objloader}",
        "%{IncludeDir.freetype}",
        "%{IncludeDir.nanovg}",
        "%{IncludeDir.tinyfiledialogs}",
        "%{IncludeDir.instrumentation}"
    }

    links { "frtk" }   -- Premake adds the "d" suffix in Debug automatically

    filter "system:windows"
        systemversion "latest"
        defines { "FRTK_PLATFORM_WINDOWS", "GLFW_EXPOSE_NATIVE_WIN32" }
        buildoptions { "/utf-8" }

    filter "system:linux"
        defines { "FRTK_PLATFORM_LINUX", 
    ---    "GLFW_EXPOSE_NATIVE_X11"
     }
        links { "GL", "dl", "pthread", "X11", "Xrandr", "Xinerama", "Xxf86vm", "Xcursor" }

    filter "configurations:Debug"
        runtime "Debug"
        symbols "on"

    filter "configurations:Release"
        runtime "Release"
        optimize "on"

    filter {}