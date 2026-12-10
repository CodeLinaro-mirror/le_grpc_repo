// Copyright 2023 gRPC authors.
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
//     http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.

#include "src/core/lib/security/authorization/stdout_logger.h"

#include <grpc/grpc_audit_logging.h>
#include <grpc/support/json.h>
#include <grpc/support/port_platform.h>

#include <cstdio>
#include <memory>
#include <string>

#include "src/core/util/grpc_check.h"
#include "src/core/util/json/json_writer.h"
#include "absl/status/statusor.h"
#include "absl/strings/string_view.h"
#include "absl/time/clock.h"
#include "absl/time/time.h"

namespace grpc_core {
namespace experimental {

namespace {

constexpr absl::string_view kName = "stdout_logger";

}  // namespace

void StdoutAuditLogger::Log(const AuditContext& context) {
  std::string log = JsonDump(Json::FromObject({
      {"grpc_audit_log",
       Json::FromObject({
           {"timestamp", Json::FromString(absl::FormatTime(absl::Now()))},
           {"rpc_method", Json::FromString(std::string(context.rpc_method()))},
           {"principal", Json::FromString(std::string(context.principal()))},
           {"policy_name",
            Json::FromString(std::string(context.policy_name()))},
           {"matched_rule",
            Json::FromString(std::string(context.matched_rule()))},
           {"authorized", Json::FromBool(context.authorized())},
       })},
  }));
  log.push_back('\n');
  std::fputs(log.c_str(), stdout);
}

absl::string_view StdoutAuditLoggerFactory::Config::name() const {
  return kName;
}

std::string StdoutAuditLoggerFactory::Config::ToString() const { return "{}"; }

absl::string_view StdoutAuditLoggerFactory::name() const { return kName; }

absl::StatusOr<std::shared_ptr<const AuditLoggerFactory::Config>>
StdoutAuditLoggerFactory::ParseAuditLoggerConfig(const Json&) {
  return std::make_shared<StdoutAuditLoggerFactory::Config>();
}

std::unique_ptr<AuditLogger> StdoutAuditLoggerFactory::CreateAuditLogger(
    std::shared_ptr<const AuditLoggerFactory::Config> config) {
  // Sanity check.
  GRPC_CHECK(config != nullptr);
  GRPC_CHECK_EQ(config->name(), name());
  return std::make_unique<StdoutAuditLogger>();
}

}  // namespace experimental
}  // namespace grpc_core
