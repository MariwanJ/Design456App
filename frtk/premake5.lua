project "frtk"
    kind "StaticLib"
    language "C++"
    cppdialect "C++17"
    staticruntime "on"

    targetdir "%{wks.location}/bin/"
    objdir "%{wks.location}/bin_obj/"

    files {
        -- your code
        "src/**.h", "src/**.cpp", "src/**.cxx", "src/**.c",

        -- GLFW core + null platform (OS backends are added below)
        "vendor/glfw/src/context.c",
        "vendor/glfw/src/init.c",
        "vendor/glfw/src/input.c",
        "vendor/glfw/src/monitor.c",
        "vendor/glfw/src/platform.c",
        "vendor/glfw/src/vulkan.c",
        "vendor/glfw/src/window.c",
        "vendor/glfw/src/egl_context.c",
        "vendor/glfw/src/osmesa_context.c",
        "vendor/glfw/src/null_*.c",


        "vendor/Glad/src/glad.c",
        "vendor/imGui/src/*.cpp",
        "vendor/ImGuizmo/src/*.cpp",
        "vendor/nanovg/src/*.c",
        "vendor/tinyfiledialogs/src/tinyfiledialogs.c",
        "vendor/objloader/src/**.cpp",
        "vendor/yaml-cpp/src/**.cpp",
        "vendor/spdlog/src/*.cpp",
        "vendor/OpenMesh/src/OpenMesh/Core/**.cc",
        "vendor/OpenMesh/src/OpenMesh/Tools/**.cc",

        -- FreeType (full standard single-file build)
        "vendor/freetype/src/autofit/autofit.c",
        "vendor/freetype/src/base/ftbase.c",
        "vendor/freetype/src/base/ftbbox.c",
        "vendor/freetype/src/base/ftbdf.c",
        "vendor/freetype/src/base/ftbitmap.c",
        "vendor/freetype/src/base/ftcid.c",
        "vendor/freetype/src/base/ftdebug.c",
        "vendor/freetype/src/base/ftfstype.c",
        "vendor/freetype/src/base/ftgasp.c",
        "vendor/freetype/src/base/ftglyph.c",
        "vendor/freetype/src/base/ftgxval.c",
        "vendor/freetype/src/base/ftinit.c",
        "vendor/freetype/src/base/ftmm.c",
        "vendor/freetype/src/base/ftotval.c",
        "vendor/freetype/src/base/ftpatent.c",
        "vendor/freetype/src/base/ftpfr.c",
        "vendor/freetype/src/base/ftstroke.c",
        "vendor/freetype/src/base/ftsynth.c",
        "vendor/freetype/src/base/ftsystem.c",
        "vendor/freetype/src/base/fttype1.c",
        "vendor/freetype/src/base/ftwinfnt.c",
        "vendor/freetype/src/bdf/bdf.c",
        "vendor/freetype/src/cache/ftcache.c",
        "vendor/freetype/src/cff/cff.c",
        "vendor/freetype/src/cid/type1cid.c",
        "vendor/freetype/src/gzip/ftgzip.c",
        "vendor/freetype/src/lzw/ftlzw.c",
        "vendor/freetype/src/pcf/pcf.c",
        "vendor/freetype/src/pfr/pfr.c",
        "vendor/freetype/src/psaux/psaux.c",
        "vendor/freetype/src/pshinter/pshinter.c",
        "vendor/freetype/src/psnames/psnames.c",
        "vendor/freetype/src/raster/raster.c",
        "vendor/freetype/src/sdf/sdf.c",
        "vendor/freetype/src/sfnt/sfnt.c",
        "vendor/freetype/src/smooth/smooth.c",
        "vendor/freetype/src/svg/svg.c",
        "vendor/freetype/src/truetype/truetype.c",
        "vendor/freetype/src/type1/type1.c",
        "vendor/freetype/src/type42/type42.c",
        "vendor/freetype/src/winfonts/winfnt.c",
    }

    -- Files that cannot be compiled on MSVC or are not needed
    removefiles {
        "vendor/OpenMesh/src/OpenMesh/Tools/Utils/Gnuplot.cc",  -- needs POSIX unistd.h
    }

    includedirs {
        "src",
        "vendor/glfw/src",          -- GLFW's internal headers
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
        "%{IncludeDir.instrumentation}",
    }

    defines { "FT2_BUILD_LIBRARY" }

    -- GLFW_INCLUDE_NONE must NOT be defined for GLFW's own sources
    filter "files:src/**"
        defines { "GLFW_INCLUDE_NONE" }

    filter "files:vendor/imGui/**"
        defines { "GLFW_INCLUDE_NONE" }

    filter "system:windows"
        systemversion "latest"
        files {
            "vendor/glfw/src/win32_*.c",
            "vendor/glfw/src/wgl_context.c",
        }
        defines {
            "_GLFW_WIN32",
            "GLFW_EXPOSE_NATIVE_WIN32",
            "FRTK_PLATFORM_WINDOWS",
        }
        links {  -- system libs only; Premake passes them on to the app
            "opengl32", "gdiplus", "comctl32", "comdlg32", "gdi32", "user32",
            "shell32", "ole32", "oleaut32", "uuid", "advapi32", "ws2_32", "winspool",
        }
        buildoptions { "/utf-8", "/bigobj" }   -- /bigobj: OpenMesh templates

    filter "system:linux"
        pic "On"
        files {
            "vendor/glfw/src/x11_*.c",
            "vendor/glfw/src/xkb_unicode.c",
            "vendor/glfw/src/posix_*.c",
            "vendor/glfw/src/glx_context.c",
            "vendor/glfw/src/linux_joystick.c",
        }
        defines {
            "_GLFW_X11",
           --- "GLFW_EXPOSE_NATIVE_X11",
            "FRTK_PLATFORM_LINUX",
        }
        links { "GL", "dl", "pthread" }

    filter "configurations:Debug"
        runtime "Debug"
        symbols "on"
        targetsuffix "d"

    filter "configurations:Release"
        runtime "Release"
        optimize "on"

    filter {}