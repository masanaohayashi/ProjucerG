#pragma once

#include <string>
#include <vector>

namespace ondevice {

struct BundleRequest
{
    std::string appFolder;          // ends in .app
    std::string executablePath;     // linked binary to copy in
    std::string bundleId;
    std::string name;
    std::string minimumOSVersion = "17.0";
    /** Full Info.plist XML from the .jucer settings. Empty falls back to a minimal built-in plist. */
    std::string infoPlist;
    /** Absolute paths of files/folders to copy into the bundle root (Xcode's Copy Bundle Resources). */
    std::vector<std::string> resources;
    bool simulator = false;
};

bool writeAppBundle (const BundleRequest&, std::string& error);

/** Zip the parent of a Payload/<Name>.app tree. ipaPath must be outside that parent. */
bool writeIpa (const std::string& appFolder,
               const std::string& ipaPath,
               std::string& error);

} // namespace ondevice
