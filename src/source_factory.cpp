#include "../include/source_factory.hpp"
#include "../include/source.hpp"
#include "../include/CLI_manager.hpp"

#include <stdexcept>
#include <string>

std::unique_ptr<HeatSource> createSource(const ProgramOptions& options) {

    if (options.sourceType == "uniform") {
        return std::unique_ptr<HeatSource>(new UniformSource(600.0));
    }

    if (options.sourceType == "hotspot") {
        return std::unique_ptr<HeatSource>(new HotSpotSource());
    }

    if (options.sourceType == "manufactured") {
        return std::unique_ptr<HeatSource>(new ManufacturedSource());
    }

    throw std::invalid_argument(
        "Unknown source type: " + options.sourceType
    );
}