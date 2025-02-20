/*
 * Copyright (c) 2019 SK Telecom Co., Ltd. All rights reserved.
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

#include "endpoint_detector.h"
#include "../tyche/include/libEpdApi.h"

long Java_com_sktelecom_ap_epdjavawrapper_EndpointDetector_epd_1client_1start(const char *model_file, EpdParam param)
{
	struct stat stat_buf;

	epdClientSetDebugOutput(0);
	model_file = "/Users/sum/workspace/02.AUTO/epd-test/src/main/resources/skt_epd_model.raw";

	if (!model_file) {
		fprintf(stderr, "model_file is empty\n");
		return -1;
	}

	if (stat(model_file, &stat_buf) < 0) {
		fprintf(stderr, "errno[%d]: %s (%s)\n", errno, strerror(errno),
			model_file);
		return -2;
	}

	if (epd_handle != NULL)
		epdClientChannelRELEASE(epd_handle);

	void *epd_handle = epdClientChannelSTART(model_file, param.sample_rate,
					   param.input_type, param.output_type,
					   1, param.max_speech_duration_secs,
					   param.time_out_secs,
					   param.pause_length_msecs);

	return (long)epd_handle;
}

EpdStatus Java_com_sktelecom_ap_epdjavawrapper_EndpointDetector_epd_1client_1run(long handle, char *data, int size)
{
    void *epd_handle = (void *)handle;
	if (epd_handle == NULL)
		return EPD_INVALID_HANDLE;

	return (EpdStatus)epdClientChannelRUN(epd_handle, (short *)data, size,
					      0);
}

int Java_com_sktelecom_ap_epdjavawrapper_EndpointDetector_epd_1client_1get_1output_1size(long handle)
{
    void *epd_handle = (void *)handle;
	if (epd_handle == NULL)
		return -1;

	return epdClientChannelGetOutputDataSize(epd_handle);
}

int Java_com_sktelecom_ap_epdjavawrapper_EndpointDetector_epd_1client_1get_1output(long handle, char *buffer, int buffer_size)
{
    void *epd_handle = (void *)handle;
	if (epd_handle == NULL)
		return -1;

	return epdClientChannelGetOutputData(epd_handle, buffer, buffer_size);
}

int Java_com_sktelecom_ap_epdjavawrapper_EndpointDetector_epd_1client_1get_1msec_1start_1detect(long handle)
{
    void *epd_handle = (void *)handle;
	if (epd_handle == NULL)
		return -1;

	return epdClientGetSpeechStartDetectPoint(epd_handle);
}

int Java_com_sktelecom_ap_epdjavawrapper_EndpointDetector_epd_1client_1get_1msec_1end_1detect(long handle)
{
    void *epd_handle = (void *)handle;
	if (epd_handle == NULL)
		return -1;

	return epdClientGetSpeechEndDetectPoint(epd_handle);
}

int Java_com_sktelecom_ap_epdjavawrapper_EndpointDetector_epd_1client_1get_1speech_1boundary(long handle, int *start_time, int *end_time)
{
    void *epd_handle = (void *)handle;
	if (epd_handle == NULL)
		return -1;

	return epdClientChannelGetSpeechBoundary(epd_handle, start_time,
						 end_time, 0, 0);
}

int Java_com_sktelecom_ap_epdjavawrapper_EndpointDetector_epd_1client_1save_1speech_1data(long handle, const char *path, const char *file)
{
    void *epd_handle = (void *)handle;
	if (epd_handle == NULL)
		return -1;

	return epdClientSaveRecordedSpeechData(epd_handle, path, file);
}

void Java_com_sktelecom_ap_epdjavawrapper_EndpointDetector_epd_1client_1set_1log(int enable)
{
	epdClientSetDebugOutput(enable);
}

int Java_com_sktelecom_ap_epdjavawrapper_EndpointDetector_epd_1client_1release(long handle)
{
    void *epd_handle = (void *)handle;
	if (epd_handle == NULL)
		return -1;

	int ret = epdClientChannelRELEASE(epd_handle);
	epd_handle = NULL;

	return ret;
}
