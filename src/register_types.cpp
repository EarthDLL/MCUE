#include "register_types.h"

#include <gdextension_interface.h>
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/core/defs.hpp>
#include <godot_cpp/godot.hpp>

#include "Input/CameraControl.h"
#include "Level/Chunk/ChunkManager.h"
#include "Level/Dimension/DimensionInfo.h"
#include "Level/World.h"
#include "Main/Client.h"
#include "Blocks/BlockManager.h"
#include "Render/RenderManager.h"
#include "Resource/ResManager.h"
#include "Blocks/Block.h"
#include "GUI/Init.h"
#include "Entities/EntityManager.h"
#include "Input/CameraControlKeyBoard.h"
#include "Input/CameraControlScreen.h"
#include "Tool/Debugger.h"


using namespace godot;

void initialize_gdextension_types(ModuleInitializationLevel p_level)
{
	if (p_level != MODULE_INITIALIZATION_LEVEL_SCENE) {
		return;
	}
	GDREGISTER_CLASS(minecraft::ChunkManager);
	GDREGISTER_CLASS(minecraft::Client);
	GDREGISTER_CLASS(minecraft::RenderManager);
	GDREGISTER_CLASS(minecraft::ResManager);
	GDREGISTER_CLASS(minecraft::TextureInfo);
	GDREGISTER_CLASS(minecraft::BlockManager);
	GDREGISTER_CLASS(minecraft::GUI::GUIInit);
	GDREGISTER_CLASS(minecraft::World);
	GDREGISTER_CLASS(minecraft::Dimension);
	GDREGISTER_CLASS(minecraft::EntityManager);
	GDREGISTER_CLASS(minecraft::DimensionInfo);
	GDREGISTER_CLASS(minecraft::CameraControl);
	GDREGISTER_CLASS(minecraft::CameraControlKeyBoard);
	GDREGISTER_CLASS(minecraft::CameraControlScreen);
	GDREGISTER_CLASS(minecraft::Debugger);
}

void uninitialize_gdextension_types(ModuleInitializationLevel p_level) {
	if (p_level != MODULE_INITIALIZATION_LEVEL_SCENE) {
		return;
	}
}

extern "C"
{
	// Initialization
	GDExtensionBool GDE_EXPORT mcue_init(GDExtensionInterfaceGetProcAddress p_get_proc_address, GDExtensionClassLibraryPtr p_library, GDExtensionInitialization *r_initialization)
	{
		GDExtensionBinding::InitObject init_obj(p_get_proc_address, p_library, r_initialization);
		init_obj.register_initializer(initialize_gdextension_types);
		init_obj.register_terminator(uninitialize_gdextension_types);
		init_obj.set_minimum_library_initialization_level(MODULE_INITIALIZATION_LEVEL_SCENE);

		return init_obj.init();
	}
}