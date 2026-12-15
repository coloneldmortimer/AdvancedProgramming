#ifndef SOURCE_FACTORY_HPP
#define SOURCE_FACTORY_HPP

#include <memory>

#include "CLI_manager.hpp"
#include "source.hpp"

std::unique_ptr<HeatSource> createSource(const ProgramOptions& options);

#endif