
#ifndef SOURCE_FACTORY_HPP
#define SOURCE_FACTORY_HPP

#include <memory>

#include "source.hpp"

struct ProgramOptions;

std::unique_ptr<HeatSource> createSource(const ProgramOptions& options);

#endif
