# src/CMakeLists.txt
add_executable(gep
	main.cpp
	game.cpp
	input/input_system.cpp
	time/TimeManager.cpp
	core/component_interface.hpp
	core/game_object.hpp
	core/file_loader.hpp
	renderer/shader.cpp
	renderer/renderer2D.cpp
	renderer/texture.cpp
	components/sprite.hpp
	components/enemy.hpp
	components/tower.hpp
	core/resource_manager.hpp
	core/scene.hpp
	core/level.hpp
	core/wave_manager.hpp
	core/ui.hpp
)

target_compile_features(gep PRIVATE cxx_std_23)
target_link_libraries(gep PRIVATE
	SDL3::SDL3
	SDL3_image::SDL3_image
	GLAD
	glm::glm-header-only
)

set(ASSETS_INPUT_DIRECTORY 
	"${CMAKE_SOURCE_DIR}/assets" 
	CACHE STRING "Input directory of in-game assets")

add_custom_target(CopyAssets
	COMMAND ${CMAKE_COMMAND} -E copy_directory_if_different ${ASSETS_INPUT_DIRECTORY} $<TARGET_FILE_DIR:gep>/assets
)

add_dependencies(gep CopyAssets)
