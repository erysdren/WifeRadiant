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
#include "ufbx/ufbx.h"

/* uncomment when debugging this module */
#define DEBUG_PM_FBX

/* _fbx_canload:
 *	validates an FBX model file.
 */
static int _fbx_canload(PM_PARAMS_CANLOAD) {
	ufbx_load_opts opts = { 0 };
	ufbx_error error;

	ufbx_scene* scene = ufbx_load_memory(buffer, bufSize, &opts, &error);

	if (!scene || error.type != UFBX_ERROR_NONE) {
		char errorBuffer[1024];
		ufbx_format_error(errorBuffer, sizeof(errorBuffer), &error);
		_pico_printf(PICO_ERROR, "ufbx_load_memory() failed, error message was '%s'", errorBuffer);
		return PICO_PMV_ERROR;
	}

	ufbx_free_scene(scene);

	return PICO_PMV_OK;
}

/* _fbx_load:
 *	loads a FBX model file.
 */
static picoModel_t *_fbx_load(PM_PARAMS_LOAD) {
	picoModel_t* model = NULL;
	ufbx_scene* scene = NULL;
	ufbx_error error;
	ufbx_load_opts opts = { 0 };

	/* do frame check */
	if (frameNum < 0 || frameNum >= 1) {
		_pico_printf(PICO_ERROR, "Invalid or out-of-range FBX frame specified");
		return NULL;
	}

	/* create new pico model */
	model = PicoNewModel();
	if (model == NULL) {
		return NULL;
	}

	/* load fbx */
	scene = ufbx_load_memory(buffer, bufSize, &opts, &error);
	if (!scene || error.type != UFBX_ERROR_NONE) {
		char errorBuffer[1024];
		ufbx_format_error(errorBuffer, sizeof(errorBuffer), &error);
		_pico_printf(PICO_ERROR, "ufbx_load_memory() failed, error message was '%s'", errorBuffer);
		PicoFreeModel(model);
		return NULL;
	}

	/* do model setup */
	PicoSetModelFrameNum(model, frameNum);
	PicoSetModelNumFrames(model, 1);
	PicoSetModelName(model, fileName);
	PicoSetModelFileName(model, fileName);

	/* FIXME: do mesh loading here */
	for (size_t i = 0; i < scene->nodes.count; i++) {
		ufbx_node *node = scene->nodes.data[i];
		if (node->is_root)
			continue;
		if (node->mesh) {

		}
	}

	/* return allocated pico model */
	ufbx_free_scene(scene);
	return model;
}

/* pico file format module definition */
const picoModule_t picoModuleFBX =
{
	"1.0",                      /* module version string */
	"FBX",                      /* module display name */
	"erysdren",                 /* author's name */
	"2026 erysdren",            /* module copyright */
	{
		"fbx",NULL,NULL,NULL    /* default extensions to use */
	},
	_fbx_canload,               /* validation routine */
	_fbx_load,                  /* load routine */
	NULL,                       /* save validation routine */
	NULL                        /* save routine */
};
