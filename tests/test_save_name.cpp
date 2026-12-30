// SPDX-License-Identifier: GPL-3.0-or-later
#include <catch2/catch_test_macros.hpp>

#include "SaveName.hpp"

#include "crosspad/platform/PlatformServices.hpp"
#include "crosspad/platform/PosixFileSystem.hpp"

#include <filesystem>
#include <fstream>
#include <random>
#include <string>

namespace fs = std::filesystem;

namespace {

struct Card final : crosspad::PosixFileSystem {
    fs::path root = fs::temp_directory_path() / ("pitchplay_" + std::to_string(std::random_device{}()));
    bool failing = false;
    Card()
    {
        fs::create_directories(root / "crosspad/pitchplay/Keys");
        std::ofstream(root / "crosspad/pitchplay/Keys/instrument.json") << "{}";
        crosspad::setKitPathFsPrefix(root.string());
        crosspad::getPlatformServices().setFileSystem(this);
    }
    ~Card()
    {
        crosspad::getPlatformServices().setFileSystem(nullptr);
        crosspad::setKitPathFsPrefix("");
        std::error_code ec;
        fs::remove_all(root, ec);
    }
    crosspad::FsStat stat(const char* path, crosspad::FileStat* out) override
    {
        return failing ? crosspad::FsStat::Failed : PosixFileSystem::stat(path, out);
    }
};

const std::string kKeys = "/crosspad/pitchplay/Keys/instrument.json";
const std::string kNew  = "/crosspad/pitchplay/New/instrument.json";

} // namespace

TEST_CASE("save as: another instrument's name is taken, one's own and a new one are not", "[save]")
{
    Card card;
    CHECK(pitchplay::name_taken(kKeys, ""));
    CHECK(pitchplay::name_taken(kKeys, kNew));
    CHECK_FALSE(pitchplay::name_taken(kKeys, kKeys));
    CHECK_FALSE(pitchplay::name_taken(kNew, ""));
    card.failing = true;
    CHECK(pitchplay::name_taken(kNew, ""));
    CHECK_FALSE(pitchplay::name_taken(kKeys, kKeys));
}

TEST_CASE("save as: another one's name is asked about once, and each time anew", "[save]")
{
    Card card;
    pitchplay::SaveQuestion q;
    REQUIRE(q.ask(kKeys, ""));
    SECTION("the same name again is the yes, for one save") {
        CHECK_FALSE(q.ask(kKeys, ""));
        CHECK(q.ask(kKeys, ""));
    }
    SECTION("cancelled, left, or another instrument: asked again") {
        q.forget();
        CHECK(q.ask(kKeys, ""));
    }
    SECTION("another name in between: asked again") {
        CHECK_FALSE(q.ask(kNew, ""));
        CHECK(q.ask(kKeys, ""));
    }
}
