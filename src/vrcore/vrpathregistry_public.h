/*
 *
 * Copyright (c) 2025, NeXTHub Corporation. All Rights Reserved.
 * DO NOT ALTER OR REMOVE COPYRIGHT NOTICES OR THIS FILE HEADER.
 *
 * Author: Tunjay Akbarli
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at:
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 *
 * Please contact NeXTHub Corporation, 651 N Broad St, Suite 201,
 * Middletown, DE 19709, New Castle County, USA.
 *
 */
#pragma once

#include <string>
#include <vector>
#include <stdint.h>

static const char *k_pchRuntimeOverrideVar = "VR_OVERRIDE";
static const char *k_pchConfigOverrideVar = "VR_CONFIG_PATH";
static const char *k_pchLogOverrideVar = "VR_LOG_PATH";

static const uint32_t k_unSteamVRAppId = 250820;
static const uint32_t k_unSteamVRMainAppId = 330050;


class CVRPathRegistry_Public
{
public:
	static std::string GetVRPathRegistryFilename();
	static std::string GetOpenVRConfigPath();
	static uint32_t GetSteamAppId();
	static bool IsSteamVRMain();
	static uint32_t InitSteamAppId();
	static bool IsChildOfVRServer();
public:
	CVRPathRegistry_Public();

	/** Returns paths using the path registry and the provided override values. Pass NULL for any paths you don't care about. 
	* Returns false if the path registry could not be read. Valid paths might still be returned based on environment variables. */
	static bool GetPaths( std::string *psRuntimePath, std::string *psConfigPath, std::string *psLogPath, const char *pchConfigPathOverride, const char *pchLogPathOverride, std::vector<std::string> *pvecExternalDrivers = NULL );

	bool BLoadFromFile( std::string *psError = nullptr );
	bool BSaveToFile() const;

	bool ToJsonString( std::string &sJsonString );

	// methods to get the current values
	std::string GetRuntimePath() const;
	std::string GetConfigPath() const;
	std::string GetLogPath() const;

protected:
	typedef std::vector< std::string > StringVector_t;

	// index 0 is the current setting
	StringVector_t m_vecRuntimePath;
	StringVector_t m_vecLogPath;
	StringVector_t m_vecConfigPath;

	// full list of external drivers
	StringVector_t m_vecExternalDrivers;
};
