#ifndef SOURCE_FACTORY_HPP
#define SOURCE_FACTORY_HPP

#include <memory>

#include "CLI_manager.hpp"
#include "source.hpp"

// Convert "sourceType" string argument ("uniform", "hotspot" or "manufactured")
// of a ProgramOptions object to the corresponding HeatSource object
std::unique_ptr<HeatSource> createSource(const ProgramOptions& options);

#endif