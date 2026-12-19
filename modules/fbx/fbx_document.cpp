/**************************************************************************/
/*  fbx_document.cpp                                                      */
/**************************************************************************/
/*                         This file is part of:                          */
/*                             NORTHSTAR ENGINE                               */
/*                        https://northstarengine.org                         */
/**************************************************************************/
/* Copyright (c) 2014-present Northstar Engine contributors (see AUTHORS.md). */
/* Copyright (c) 2007-2014 Juan Linietsky, Ariel Manzur.                  */
/*                                                                        */
/* Permission is hereby granted, free of charge, to any person obtaining  */
/* a copy of this software and associated documentation files (the        */
/* "Software"), to deal in the Software without restriction, including    */
/* without limitation the rights to use, copy, modify, merge, publish,    */
/* distribute, sublicense, and/or sell copies of the Software, and to     */
/* permit persons to whom the Software is furnished to do so, subject to  */
/* the following conditions:                                              */
/*                                                                        */
/* The above copyright notice and this permission notice shall be         */
/* included in all copies or substantial portions of the Software.        */
/*                                                                        */
/* THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND,        */
/* EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF     */
/* MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. */
/* IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY   */
/* CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT,   */
/* TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE      */
/* SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.                 */
/**************************************************************************/

#include "fbx_document.h"

#include "core/error/error_macros.h"
#include "core/io/file_access.h"
#include "core/typedefs.h"

#include <assimp/Exporter.hpp>
#include <assimp/Importer.hpp>
#include <assimp/postprocess.h>
#include <assimp/scene.h>

Error FBXDocument::append_from_file(const String &p_path, Ref<GLTFState> p_state, uint32_t p_flags, const String &p_base_path) {
	Ref<FileAccess> file = FileAccess::open(p_path, FileAccess::READ);
	ERR_FAIL_COND_V_MSG(file.is_null(), ERR_CANT_OPEN, "Cannot open file: " + p_path);
	PackedByteArray bytes;
	bytes.resize(file->get_length());
	const uint64_t read = file->get_buffer(bytes.ptrw(), bytes.size());
	ERR_FAIL_COND_V_MSG(read != (uint64_t)bytes.size(), ERR_FILE_CANT_READ, "Cannot read file: " + p_path);
	return append_from_buffer(bytes, p_base_path.is_empty() ? p_path.get_base_dir() : p_base_path, p_state, p_flags);
}

Error FBXDocument::append_from_buffer(const PackedByteArray &p_bytes, const String &p_base_path, Ref<GLTFState> p_state, uint32_t p_flags) {
	ERR_FAIL_COND_V_MSG(p_bytes.is_empty(), ERR_FILE_CANT_READ, "FBX file is empty.");

	// Parse with Assimp, then convert to GLB and let the GLTF pipeline do the
	// rest. Triangulate matches glTF's triangle primitives, FlipUVs matches the
	// glTF UV origin (previously done by hand on the ufbx path), and
	// LimitBoneWeights keeps skinning within glTF's four influences per vertex.
	Assimp::Importer importer;
	const unsigned int import_flags = aiProcess_Triangulate | aiProcess_FlipUVs | aiProcess_LimitBoneWeights;
	const aiScene *scene = importer.ReadFileFromMemory(p_bytes.ptr(), (size_t)p_bytes.size(), import_flags, "fbx");
	ERR_FAIL_COND_V_MSG(scene == nullptr || scene->mRootNode == nullptr, ERR_FILE_CANT_READ,
			"Assimp failed to parse the FBX file: " + String(importer.GetErrorString()));

	Assimp::Exporter exporter;
	const aiExportDataBlob *blob = exporter.ExportToBlob(scene, "glb2", 0u);
	ERR_FAIL_COND_V_MSG(blob == nullptr || blob->data == nullptr, ERR_FILE_CANT_WRITE,
			"Assimp failed to convert the FBX scene to GLB: " + String(exporter.GetErrorString()));

	PackedByteArray glb;
	glb.resize((int64_t)blob->size);
	memcpy(glb.ptrw(), blob->data, (size_t)blob->size);
	return GLTFDocument::append_from_buffer(glb, p_base_path, p_state, p_flags);
}

Error FBXDocument::append_from_scene(Node *p_node, Ref<GLTFState> p_state, uint32_t p_flags) {
	// FBX export is not supported.
	return ERR_UNAVAILABLE;
}

PackedByteArray FBXDocument::generate_buffer(Ref<GLTFState> p_state) {
	// FBX export is not supported.
	return PackedByteArray();
}

Error FBXDocument::write_to_filesystem(Ref<GLTFState> p_state, const String &p_path) {
	// FBX export is not supported.
	return ERR_UNAVAILABLE;
}

void FBXDocument::set_naming_version(int p_version) {
	_naming_version = p_version;
}

int FBXDocument::get_naming_version() const {
	return _naming_version;
}
