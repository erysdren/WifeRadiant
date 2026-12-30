/* -----------------------------------------------------------------------------

   PicoModel Library

   Copyright (c) 2002, Randy Reddig & seaw0lf
   All rights reserved.

   Redistribution and use in source and binary forms, with or without modification,
   are permitted provided that the following conditions are met:

   Redistributions of source code must retain the above copyright notice, this list
   of conditions and the following disclaimer.

   Redistributions in binary form must reproduce the above copyright notice, this
   list of conditions and the following disclaimer in the documentation and/or
   other materials provided with the distribution.

   Neither the names of the copyright holders nor the names of its contributors may
   be used to endorse or promote products derived from this software without
   specific prior written permission.

   THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" AND
   ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
   WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
   DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT OWNER OR CONTRIBUTORS BE LIABLE FOR
   ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
   (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES;
   LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON
   ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
   (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
   SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.

   ----------------------------------------------------------------------------- */



/* dependencies */
#include "picointernal.h"
#include "cgltf/cgltf.h"

/* uncomment when debugging this module */
#define DEBUG_PM_GLTF

static const char* cgltf_result_strings[cgltf_result_max_enum] = {
	"cgltf_result_success",
	"cgltf_result_data_too_short",
	"cgltf_result_unknown_format",
	"cgltf_result_invalid_json",
	"cgltf_result_invalid_gltf",
	"cgltf_result_invalid_options",
	"cgltf_result_file_not_found",
	"cgltf_result_io_error",
	"cgltf_result_out_of_memory",
	"cgltf_result_legacy_gltf",
};

static void* _gltf_malloc(void* user, cgltf_size size) {
	return _pico_alloc(size);
}

static void _gltf_free(void* user, void* ptr) {
	_pico_free(ptr);
}

static cgltf_result _gltf_read(const struct cgltf_memory_options* memory_options, const struct cgltf_file_options* file_options, const char* path, cgltf_size* size, void** data) {
	unsigned char* buffer = NULL;
	int bufSize = 0;

	_pico_load_file(path, &buffer, &bufSize);

	if (buffer == NULL || bufSize <= 0) {
		return cgltf_result_file_not_found;
	}

	*data = (void*)buffer;
	*size = (cgltf_size)bufSize;

	return cgltf_result_success;
}

static void _gltf_release(const struct cgltf_memory_options* memory_options, const struct cgltf_file_options* file_options, void* data) {
	_pico_free_file(data);
}

static const cgltf_options _gltf_options = {
	cgltf_file_type_invalid,
	0,
	{
		_gltf_malloc,
		_gltf_free,
		NULL
	},
	{
		_gltf_read,
		_gltf_release,
		NULL
	}
};

/* _gltf_canload:
 *	validates a GLTF model file.
 */
static int _gltf_canload(PM_PARAMS_CANLOAD) {
	cgltf_data* data = NULL;
	cgltf_result result;

	result = cgltf_parse(&_gltf_options, buffer, bufSize, &data);

	if (result != cgltf_result_success) {
		_pico_printf(PICO_ERROR, "cgltf_parse() failed, result code was '%s'", cgltf_result_strings[result]);
		switch (result) {
			case cgltf_result_data_too_short: return PICO_PMV_ERROR_SIZE;
			case cgltf_result_unknown_format: return PICO_PMV_ERROR_IDENT;
			case cgltf_result_invalid_json: return PICO_PMV_ERROR_IDENT;
			case cgltf_result_invalid_gltf: return PICO_PMV_ERROR_IDENT;
			case cgltf_result_invalid_options: return PICO_PMV_ERROR_LOADER;
			case cgltf_result_file_not_found: return PICO_PMV_ERROR_IO;
			case cgltf_result_io_error: return PICO_PMV_ERROR_IO;
			case cgltf_result_out_of_memory: return PICO_PMV_ERROR_MEMORY;
			case cgltf_result_legacy_gltf: return PICO_PMV_ERROR_VERSION;
			default: break;
		}

		return PICO_PMV_ERROR;
	}

	/* file seems to be a valid gltf */
	cgltf_free(data);
	return PICO_PMV_OK;
}

/* _gltf_load:
 *	loads a GLTF model file.
 */
static picoModel_t *_gltf_load(PM_PARAMS_LOAD) {
	picoModel_t *model = NULL;
	picoShader_t** shaders = NULL;
	cgltf_data* data = NULL;
	cgltf_result result;

	/* do frame check */
	if (frameNum < 0 || frameNum >= 1) {
		_pico_printf(PICO_ERROR, "Invalid or out-of-range GLTF frame specified");
		return NULL;
	}

	/* create new pico model */
	model = PicoNewModel();
	if (model == NULL) {
		return NULL;
	}

	/* load gltf */
	result = cgltf_parse(&_gltf_options, buffer, bufSize, &data);
	if (result != cgltf_result_success) {
		_pico_printf(PICO_ERROR, "cgltf_parse() failed, result code was '%s'", cgltf_result_strings[result]);
		PicoFreeModel(model);
		return NULL;
	}

	/* load buffer data if needed */
	result = cgltf_load_buffers(&_gltf_options, data, fileName);
	if (result != cgltf_result_success) {
		_pico_printf(PICO_ERROR, "cgltf_load_buffers() failed, result code was '%s'", cgltf_result_strings[result]);
		PicoFreeModel(model);
		return NULL;
	}

	/* do model setup */
	PicoSetModelFrameNum(model, frameNum);
	PicoSetModelNumFrames(model, 1);
	PicoSetModelName(model, fileName);
	PicoSetModelFileName(model, fileName);

	/* iterate over materials */
	if (data->materials) {
		shaders = _pico_alloc(data->materials_count * sizeof(picoShader_t*));
		for (cgltf_size i = 0; i < data->materials_count; i++) {
			shaders[i] = PicoNewShader(model);
			PicoSetShaderName(shaders[i], data->materials[i].name);
		}
	}

	/* iterate over meshes */
	for (cgltf_size i = 0; i < data->meshes_count; i++) {
		cgltf_mesh* srcMesh = &data->meshes[i];

		/* iterate over primitives */
		for (cgltf_size j = 0; j < srcMesh->primitives_count; j++) {
			picoSurface_t* dstSurface;
			cgltf_primitive* srcPrimitive;

			/* get source primitive */
			srcPrimitive = &srcMesh->primitives[j];

			/* check primitive type */
			if (srcPrimitive->type != cgltf_primitive_type_triangles)
				continue;

			/* allocate surface */
			dstSurface = PicoNewSurface(model);

			/* we only take triangles */
			PicoSetSurfaceType(dstSurface, PICO_TRIANGLES);

			/* set shader */
			if (srcPrimitive->material) {
				PicoSetSurfaceShader(dstSurface, shaders[srcPrimitive->material - data->materials]);
			}

			/* get accessors */
			const cgltf_accessor* positionAccessor = cgltf_find_accessor(srcPrimitive, cgltf_attribute_type_position, 0);
			const cgltf_accessor* normalAccessor = cgltf_find_accessor(srcPrimitive, cgltf_attribute_type_normal, 0);
			const cgltf_accessor* texcoordAccessor = cgltf_find_accessor(srcPrimitive, cgltf_attribute_type_texcoord, 0);
			const cgltf_accessor* tangentAccessor = cgltf_find_accessor(srcPrimitive, cgltf_attribute_type_tangent, 0);
			const cgltf_accessor* indexAccessor = srcPrimitive->indices;

			/* validate */
			if (!positionAccessor || !indexAccessor)
				continue;

			/* get surface data */
			void* surfaceData = NULL;
			cgltf_size surfaceDataSize = 0;
			uint32_t* tempIndices = NULL;
			float* tempPositions = NULL;
			float* tempNormals = NULL;
			float* tempTexcoords = NULL;
			float* tempTangents = NULL;

			cgltf_size numIndices = 0;
			cgltf_size numPositions = 0;
			cgltf_size numNormals = 0;
			cgltf_size numTexcoords = 0;
			cgltf_size numTangents = 0;

			/* count indices */
			numIndices = cgltf_accessor_unpack_indices(indexAccessor, NULL, sizeof(uint32_t), 0);

			/* count positions */
			numPositions = cgltf_accessor_unpack_floats(positionAccessor, NULL, 0);

			/* count normals */
			if (normalAccessor) {
				numNormals = cgltf_accessor_unpack_floats(normalAccessor, NULL, 0);
			}

			/* count texcoords */
			if (texcoordAccessor) {
				numTexcoords = cgltf_accessor_unpack_floats(texcoordAccessor, NULL, 0);
			}

			/* count tangents */
			if (tangentAccessor) {
				numTangents = cgltf_accessor_unpack_floats(tangentAccessor, NULL, 0);
			}

			surfaceDataSize += numIndices * sizeof(uint32_t);
			surfaceDataSize += numPositions * sizeof(float);
			surfaceDataSize += numNormals * sizeof(float);
			surfaceDataSize += numTexcoords * sizeof(float);
			surfaceDataSize += numTangents * sizeof(float);

			/* allocate surface data and setup pointers */
			surfaceData = _pico_alloc(surfaceDataSize);
			tempIndices = (uint32_t*)surfaceData;
			tempPositions = (float*)(tempIndices + numIndices);
			tempNormals = (float*)(tempPositions + numPositions);
			tempTexcoords = (float*)(tempNormals + numNormals);
			tempTangents = (float*)(tempTexcoords + numTexcoords);

			/* unpack accessors */
			cgltf_accessor_unpack_indices(indexAccessor, tempIndices, sizeof(uint32_t), numIndices);
			cgltf_accessor_unpack_floats(positionAccessor, tempPositions, numPositions);
			if (normalAccessor)
				cgltf_accessor_unpack_floats(normalAccessor, tempNormals, numNormals);
			if (texcoordAccessor)
				cgltf_accessor_unpack_floats(texcoordAccessor, tempTexcoords, numTexcoords);
			if (tangentAccessor)
				cgltf_accessor_unpack_floats(tangentAccessor, tempTangents, numTangents);

			/* append indices */
			cgltf_size oldNumIndices = PicoGetSurfaceNumIndexes(dstSurface);
			for (cgltf_size k = 0; k < numIndices / 3; k++) {
				PicoSetSurfaceIndex(dstSurface, oldNumIndices + (k * 3 + 0), tempIndices[k * 3 + 0]);
				PicoSetSurfaceIndex(dstSurface, oldNumIndices + (k * 3 + 1), tempIndices[k * 3 + 1]);
				PicoSetSurfaceIndex(dstSurface, oldNumIndices + (k * 3 + 2), tempIndices[k * 3 + 2]);
			}

			/* append positions */
			cgltf_size oldNumVertices = PicoGetSurfaceNumVertexes(dstSurface);
			for (cgltf_size k = 0; k < numPositions / 3; k++) {
				picoVec3_t xyz = { tempPositions[k * 3 + 0], tempPositions[k * 3 + 1], tempPositions[k * 3 + 2] };
				PicoSetSurfaceXYZ(dstSurface, oldNumVertices + k, xyz);
			}

			/* append texcoords */
			if (texcoordAccessor) {
				for (cgltf_size k = 0; k < numTexcoords / 2; k++) {
					picoVec2_t texcoord = { tempTexcoords[k * 2 + 0], tempTexcoords[k * 2 + 1] };
					PicoSetSurfaceST(dstSurface, 0, oldNumVertices + k, texcoord);
				}
			}

			/* append normals */
			if (normalAccessor) {
				for (cgltf_size k = 0; k < numNormals / 3; k++) {
					picoVec3_t normal = { tempNormals[k * 3 + 0], tempNormals[k * 3 + 1], tempNormals[k * 3 + 2] };
					PicoSetSurfaceNormal(dstSurface, oldNumVertices + k, normal);
				}
			}

			/* clean up */
			_pico_free(surfaceData);
		}
	}

	/* return allocated pico model */
	_pico_free(shaders);
	cgltf_free(data);
	return model;
}

/* pico file format module definition */
const picoModule_t picoModuleGLTF =
{
	"1.0",                      /* module version string */
	"GLTF",                     /* module display name */
	"erysdren",                 /* author's name */
	"2026 erysdren",            /* module copyright */
	{
		"gltf","glb",NULL,NULL  /* default extensions to use */
	},
	_gltf_canload,              /* validation routine */
	_gltf_load,                 /* load routine */
	NULL,                       /* save validation routine */
	NULL                        /* save routine */
};
