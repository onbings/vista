/*
 * Copyright (c) 2024-2044, OnBings. All rights reserved.
 *
 * THIS CODE AND INFORMATION IS PROVIDED "AS IS" WITHOUT WARRANTY OF ANY
 * KIND, EITHER EXPRESSED OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY AND/OR FITNESS FOR A PARTICULAR
 * PURPOSE.
 *
 * This module implements the VISTA service (business logic, no http dependency).
 *
 * Author:      Bernard HARMEL: b.harmel@gmail.com
 *
 * History:
 * V 1.00  September 25 2026  BHA : Initial release
 */
#include "onbings-vista/compiled_version.h"
#include "onbings-vista/vista_service.h"
#include <chrono>

BEGIN_VISTA_NAMESPACE()

static uint64_t S_NowInMs()
{
  return static_cast<uint64_t>(std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now().time_since_epoch()).count());
}

VistaService::VistaService(std::shared_ptr<EVS::HwFw::Ilf::ILogger> _psILogger) : mpsILogger(_psILogger), mStartTimeInMs_U64(S_NowInMs())
{
  LOG_INFO(mpsILogger, "Create Vista service");
}

VistaService::~VistaService()
{
  LOG_INFO(mpsILogger, "Delete Vista service");
}

bool VistaService::GetConfig(VISTA_CONFIG &_rConfig_X)
{
  LOG_INFO(mpsILogger, "GetConfig");
  _rConfig_X.Dummy_B = false;
  return true;
}

bool VistaService::GetStatus(VISTA_STATUS &_rStatus_X) const
{
  _rStatus_X.Version_S = ONBINGS::Vista::onbings_vista::get_version();
  _rStatus_X.UptimeInMs_U64 = S_NowInMs() - mStartTimeInMs_U64;
  return true;
}

END_VISTA_NAMESPACE()
