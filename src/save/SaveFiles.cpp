#include <save/SaveFiles.hpp>
#include <charconv>
#include <filesystem>
#include <fstream>
#include <locale>
#include <sstream>
#include <stdexcept>

namespace {
constexpr auto signature = "GAME_SAVE_V1";
constexpr auto version = "1";
constexpr std::size_t maxFileSize = 1024 * 1024;

std::uint32_t crc32(const std::string& data) {
    std::uint32_t crc = 0xffffffffu;
    for (unsigned char byte : data) {
        crc ^= byte;
        for (int bit = 0; bit < 8; ++bit) {
            crc = (crc >> 1) ^ ((crc & 1u) ? 0xedb88320u : 0u);
        }
    }
    return crc ^ 0xffffffffu;
}

[[noreturn]] void malformed() {
    throw std::runtime_error("Invalid save structure.");
}

class Reader {
public:
    explicit Reader(const std::string& text) : input_(text) {
        input_.imbue(std::locale::classic());
    }

    std::string word() {
        std::string value;
        if (!(input_ >> value)) malformed();
        return value;
    }

    void tag(const char* name) {
        if (word() != name) malformed();
    }

    unsigned number(unsigned max = 1000000000) {
        const auto token = word();
        unsigned value{};
        const auto end = token.data() + token.size();
        const auto result = std::from_chars(token.data(), end, value);
        if (result.ec != std::errc{} || result.ptr != end || value > max) malformed();
        return value;
    }

    unl::position_2d position() {
        return {number(), number()};
    }

    void finish() {
        tag("END");
        input_ >> std::ws;
        if (!input_.eof()) malformed();
    }
private:
    std::istringstream input_;
};

class StagedFile {
public:
    explicit StagedFile(const std::filesystem::path& destination) {
        for (int i = 0; i < 100; ++i) {
            auto candidate = destination;
            candidate += ".stage-" + std::to_string(i);
            std::error_code error;
            if (std::filesystem::create_directory(candidate, error)) {
                directory_ = std::move(candidate);
                return;
            }
            if (error && error != std::errc::file_exists) break;
        }
        throw std::runtime_error("Cannot create a temporary save file.");
    }

    ~StagedFile() {
        std::error_code error;
        std::filesystem::remove(file(), error);
        std::filesystem::remove(directory_, error);
    }

    std::filesystem::path file() const {
        return directory_ / "snapshot";
    }

private:
    std::filesystem::path directory_;
};
}

std::string FileValidator::validatedPayload(const std::string& filename) {
    std::ifstream file(filename, std::ios::binary | std::ios::ate);
    if (!file) throw std::runtime_error("Cannot open the save file.");
    const auto size = file.tellg();
    if (size < 0 || size > static_cast<std::streamoff>(maxFileSize)) {
        throw std::runtime_error("Invalid save file size.");
    }
    file.seekg(0);
    std::string bytes(static_cast<std::size_t>(size), '\0');
    if (!file.read(bytes.data(), static_cast<std::streamsize>(bytes.size()))) {
        throw std::runtime_error("Cannot read the save file.");
    }

    std::istringstream header(bytes);
    std::string line;
    if (!std::getline(header, line) || line != signature) {
        throw std::runtime_error("Invalid save signature.");
    }
    if (!std::getline(header, line) || line != version) {
        throw std::runtime_error("Unsupported save version.");
    }
    if (!std::getline(header, line)) malformed();
    const auto start = header.tellg();
    if (start < 0) malformed();
    const auto payload = bytes.substr(static_cast<std::size_t>(start));

    std::uint32_t expected{};
    const auto end = line.data() + line.size();
    const auto result = std::from_chars(line.data(), end, expected);
    if (result.ec != std::errc{} || result.ptr != end || crc32(payload) != expected) {
        throw std::runtime_error("Save checksum mismatch.");
    }
    return payload;
}

std::string GameSaver::serialize(const GameMemento& s) {
    std::ostringstream out;
    out.imbue(std::locale::classic());
    out << "MAP " << s.map.size.width << ' ' << s.map.size.height << '\n';
    for (const auto& terrain : s.map.tiles) out << terrain << '\n';
    out << "UNITS " << s.nextUnitId << ' ' << s.units.size() << '\n';
    for (const auto& u : s.units) {
        out << u.id << ' ' << u.family << ' ' << u.type << ' '
            << u.position.x << ' ' << u.position.y << ' ' << u.hp << ' '
            << u.maxHp << ' ' << u.armor << ' ' << u.attack << '\n';
    }
    const auto& base = s.base;
    out << "BASE " << base.hp << ' ' << base.maxHp << ' ' << base.defense << ' '
        << base.limit << ' ' << base.nextBuildingId;
    for (int amount : base.resources) out << ' ' << amount;
    out << "\nBUILDINGS " << base.buildings.size() << '\n';
    for (const auto& b : base.buildings) {
        out << b.id << ' ' << b.type << ' ' << b.position.x << ' ' << b.position.y << ' ' << b.stored_resources.size();
        for (const auto& [type, amount] : b.stored_resources) {
            out << ' ' << static_cast<unsigned>(type) << ' ' << amount;
        }
        out << '\n';
    }
    out << "RESOURCE_ITEMS " << base.resourceItems.size() << '\n';
    for (const auto& [id, type] : base.resourceItems) out << id << ' ' << type << '\n';
    out << "RESEARCH " << base.completedResearch.size() << '\n';
    for (const auto& research : base.completedResearch) out << research << '\n';
    out << "OBJECTS " << s.objects.size() << '\n';
    for (const auto& object : s.objects) {
        out << object.type << ' ' << object.position.x << ' ' << object.position.y
            << ' ' << object.charges << '\n';
    }
    out << "PROGRESS " << s.progress.turn << ' '
        << (s.progress.currentResearch.empty() ? "-" : s.progress.currentResearch)
        << ' ' << s.progress.productionQueue.size() << '\n';
    for (const auto& order : s.progress.productionQueue) {
        out << order.type << ' ' << order.family << ' ' << order.position.x << ' ' << order.position.y << '\n';
    }
    out << "END\n";
    return out.str();
}

void GameSaver::save(const GameMemento& snapshot, const std::string& filename) {
    const auto payload = serialize(snapshot);
    if (payload.size() + 64 > maxFileSize) throw std::runtime_error("The save is too large.");
    const std::filesystem::path destination(filename);
    StagedFile staged(destination);
    std::ofstream file(staged.file(), std::ios::binary);
    if (!file) throw std::runtime_error("Cannot open the temporary save file.");
    file.imbue(std::locale::classic());
    file << signature << '\n' << version << '\n' << crc32(payload) << '\n' << payload;
    file.close();
    if (!file) throw std::runtime_error("Cannot write the save file.");

    std::error_code error;
    std::filesystem::rename(staged.file(), destination, error);
    if (error) throw std::runtime_error("Cannot replace the save file.");
}

GameMemento GameLoader::load(const std::string& filename) {
    return deserialize(FileValidator::validatedPayload(filename));
}

GameMemento GameLoader::deserialize(const std::string& payload) {
    Reader in(payload);
    GameMemento s;
    in.tag("MAP");
    s.map.size = {in.number(100), in.number(100)};
    const auto cells = s.map.size.width * s.map.size.height;
    if (cells == 0) malformed();
    for (unsigned i = 0; i < cells; ++i) s.map.tiles.push_back(in.word());

    in.tag("UNITS");
    s.nextUnitId = in.number();
    auto count = in.number(cells);
    for (unsigned i = 0; i < count; ++i) {
        s.units.push_back({in.number(), in.number(2), in.number(2), in.position(),
            in.number(), in.number(), in.number(), in.number()});
    }

    in.tag("BASE");
    auto& base = s.base;
    base.hp = in.number();
    base.maxHp = in.number();
    base.defense = in.number();
    base.limit = in.number(cells);
    base.nextBuildingId = static_cast<int>(in.number());
    for (int& amount : base.resources) amount = static_cast<int>(in.number());

    in.tag("BUILDINGS");
    count = in.number(cells);
    for (unsigned i = 0; i < count; ++i) {
        Building b{static_cast<int>(in.number()), in.word(), in.position(), {}};
        const auto stocks = in.number(3);
        for (unsigned j = 0; j < stocks; ++j) {
            const auto type = static_cast<unl::resource_t>(in.number(2));
            const auto amount = static_cast<int>(in.number());
            if (!b.stored_resources.emplace(type, amount).second) malformed();
        }
        base.buildings.push_back(std::move(b));
    }
    in.tag("RESOURCE_ITEMS");
    count = in.number(10000);
    for (unsigned i = 0; i < count; ++i) {
        const auto id = in.number();
        base.resourceItems.emplace_back(id, in.number(2));
    }
    in.tag("RESEARCH");
    count = in.number(2);
    for (unsigned i = 0; i < count; ++i) base.completedResearch.push_back(in.word());

    in.tag("OBJECTS");
    count = in.number(cells);
    for (unsigned i = 0; i < count; ++i) {
        s.objects.push_back({in.word(), in.position(), in.number(1)});
    }

    in.tag("PROGRESS");
    s.progress.turn = in.number();
    s.progress.currentResearch = in.word();
    if (s.progress.currentResearch == "-") s.progress.currentResearch.clear();
    count = in.number(20);
    for (unsigned i = 0; i < count; ++i) {
        s.progress.productionQueue.push_back({in.word(), in.word(), in.position()});
    }
    in.finish();
    return s;
}

