/*
 * Copyright (c) 2024-2044, OnBings. All rights reserved.
 *
 * THIS CODE AND INFORMATION IS PROVIDED "AS IS" WITHOUT WARRANTY OF ANY
 * KIND, EITHER EXPRESSED OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY AND/OR FITNESS FOR A PARTICULAR
 * PURPOSE.
 *
 * This module defines the VISTA service: the business logic of the application without any http dependency.
 * It is used directly by the VistaEngine and is wrapped by the VistaWebServer when the REST API is enabled.
 *
 * HOW TO ADD A NEW BUSINESS OPERATION (see GetStatus as a complete example):
 *  1) Declare a plain C++ result struct and a VistaService method below (no http/json type here).
 *  2) Implement it in vista_service.cpp.
 *  3) Expose it on VistaEngine (vista_engine.h/.cpp) by forwarding to VistaService.
 *  4) Optional REST: add a handler + route in vista_web_server.h/_business.cpp that calls the VistaService
 *     method and only converts the result to JSON, then document it in assets/rest-vista.yaml.
 *
 * Author:      Bernard HARMEL: b.harmel@gmail.com
 *
 * History:
 * V 1.00  September 25 2026  BHA : Initial release
 */
#pragma once
#include <onbings-vista/vista.h>
#include <cstdint>
#include <memory>
#include <string>

BEGIN_VISTA_NAMESPACE()

//! Application configuration.
struct VISTA_CONFIG
{
  bool Dummy_B = false;
};

//! Application status (example operation result).
struct VISTA_STATUS
{
  std::string Version_S;
  uint64_t UptimeInMs_U64 = 0;
};

//! \class VistaService
//! \brief Business logic of the application. Must stay free of any http/json dependency.
class ONBINGS_VISTA_EXPORT VistaService
{
public:
  //! \brief Constructor.
  //! \param _psILogger Logger instance (can be nullptr).
  explicit VistaService(std::shared_ptr<EVS::HwFw::Ilf::ILogger> _psILogger);
  ~VistaService();
  VistaService(const VistaService &) = delete;
  VistaService &operator=(const VistaService &) = delete;

  //! \brief Collects the application configuration.
  //! \param _rConfig_X Receives the configuration.
  //! \return true on success.
  bool GetConfig(VISTA_CONFIG &_rConfig_X);

  //! \brief Example operation: reports the application version and the time elapsed since the service creation.
  //! \param _rStatus_X Receives the status.
  //! \return true on success.
  bool GetStatus(VISTA_STATUS &_rStatus_X) const;

private:
  std::shared_ptr<EVS::HwFw::Ilf::ILogger> mpsILogger;
  uint64_t mStartTimeInMs_U64 = 0;
};

END_VISTA_NAMESPACE()
