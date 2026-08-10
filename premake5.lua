newaction {
    trigger = "clean",
    description = "Remove all binaries and intermediate binaries, and vs files.",
    execute = function()
        print("Removing binaries, intermediate binaries and project files")
        os.rmdir(".build")
        os.rmdir("./build/bin")
        os.rmdir("./build/tmp")
        os.rmdir("./.vs")
        os.remove("**.sln")
        os.remove("**.vcxproj")
        os.remove("**.vcxproj.filters")
        os.remove("**.vcxproj.user")
        print("Done")
    end
}

workspace "Trainer"
    location "build"
    configurations {"Debug", "Release"}
    architecture "x64"

outputdir = "%{cfg.buildcfg}-%{cfg.system}-%{cfg.architecture}"

project "Trainer"
    kind "SharedLib"
    language "C++"
    targetextension ".asi"
    cppdialect "C++17"
    characterset "MBCS"

    files {
        "vendor/simpleini/**.h",
        "src/Utils/**.h",
        "src/Utils/**.cpp",
        "src/Natives/**.h",
        "src/scripts/**.h",
        "src/scripts/**.cpp",
        "src/Menu/**.h",
        "src/Menu/**.cpp",
        "src/Config/**.h",
        "src/Config/**.cpp",
        "src/**.h",
        "src/**.cpp",
    }

    links {
        "vendor/ScriptHookV/lib/ScriptHookV.lib",
    }

    targetdir("build/bin/" .. outputdir .. "/%{prj.name}")
    objdir("build/tmp/" .. outputdir .. "/%{prj.name}")

    filter { "configurations:Debug" }
        defines { "DEBUG" }
        symbols "On"

    filter { "configurations:Release" }
        defines { "NDEBUG" }
        optimize "On"
