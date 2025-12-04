workspace "AoC_2023_Day12"
	architecture "x86_64"
	language "C++"
	-- in normal premake this does not work, so I can omit it and put it in the buildoptions 
	-- cppdialect "C++23"
	targetdir ("%%{prj.location}/bin")
	objdir ("%%{prj.location}/bin-int")

	toolset "clang"

	flags {
		"MultiProcessorCompile",
	}

	buildoptions {
		"-std=C++23"
		"-Wall", 
		"-Wextra", 
		"-Wshadow",
		"-pedantic", 
		"-Wnon-virtual-dtor",
	}

	configurations {
		"release",
		"debug"
	}

	includedirs {
		"src",
		"../vendor/include",
		"../utils"
	}

	defines {
		"LUD_SLURPER_IMPLEMENTATION"
	}

	filter "configurations:debug"
	
		runtime "debug"
		symbols "On"

	filter "configurations:release"

		runtime "release"
		optimize "On"

project "Part1"
	kind "ConsoleApp"
	
	files { 
		"src/part1.cpp"
	}

project "Part2"
	kind "ConsoleApp"

	files { 
		"src/part2.cpp"
	}
