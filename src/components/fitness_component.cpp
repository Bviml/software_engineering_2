#include "components/fitness_component.hpp"

#include <userver/components/component_context.hpp>
#include <userver/yaml_config/merge_schemas.hpp>

#include "repositories/in_memory_repository.hpp"

namespace fitness::components {

userver::yaml_config::Schema FitnessComponent::GetStaticConfigSchema() {
  return userver::yaml_config::MergeSchemas<userver::components::ComponentBase>(R"(
type: object
description: Fitness tracker application component.
additionalProperties: false
properties:
    storage-kind:
        type: string
        description: Storage backend kind.
)");
}

FitnessComponent::FitnessComponent(const userver::components::ComponentConfig& config,
                                   const userver::components::ComponentContext& context)
    : userver::components::ComponentBase(config, context),
      repository_(std::make_unique<repositories::InMemoryFitnessRepository>()),
      auth_(*repository_),
      service_(*repository_) {}

auth::SessionService& FitnessComponent::Auth() { return auth_; }
services::FitnessService& FitnessComponent::Service() { return service_; }
cache::NoopCache& FitnessComponent::Cache() { return cache_; }
events::NoopEventPublisher& FitnessComponent::Events() { return events_; }

}  // namespace fitness::components
