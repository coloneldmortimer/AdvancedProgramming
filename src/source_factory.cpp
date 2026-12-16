#include <stdexcept>
#include <string>
#include <memory>

#include "source_factory.hpp"
#include "source.hpp"
#include "CLI_manager.hpp"

// Convert "sourceType" string argument ("uniform", "hotspot" or "manufactured")
// of a ProgramOptions object to the corresponding HeatSource object
std::unique_ptr<HeatSource> createSource(const ProgramOptions& options) {

    if (options.sourceType == "uniform") {
        return std::make_unique<UniformSource>(600.0);
    }

    if (options.sourceType == "hotspot") {
        return std::make_unique<HotSpotSource>();
    }

    if (options.sourceType == "manufactured") {
        return std::make_unique<ManufacturedSource>();
    }

    throw std::invalid_argument(
        "Unknown source type: " + options.sourceType
    );
}