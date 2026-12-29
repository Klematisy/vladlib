#pragma once

#include <memory>
#include <array>
#include <set>
#include <unordered_map>

#include "vladlib/GraphicsAPI/common.h"
#include "vladlib/GraphicsAPI/graphics_api.h"
#include "vladlib/environment.h"

VLADLIB_NAMESPACE_OPEN

struct BoxF32 {
    f32 l = 0.f, b = 0.f, r = 0.f, t = 0.f;
};

struct GlyphInfo {
    BoxF32 planeBounds;
    BoxF32 atlasBounds;
    f32 advance = 0.f;
};

struct FontTileInfo {
    std::vector<GlyphInfo> glyphs;
    gapi::ImageInfo tex;
};

struct CharTileInfo {
    const GlyphInfo* glyph = nullptr;
    const gapi::ImageInfo* tex;
};

struct SimpleChSet {
    std::set<u32> charset;
    u32 firstSymbol = 0, lastSymbol = 0;
};

class FontTile {
PUBLIC
    FontTile() = default;

    u0 CreateAtlas(const std::set<u32>& chset, u0* msdfFontHandle);

    const FontTileInfo& GetFontTileInfo() const;
READONLY
    u32 r_Size = 0;
PRIVATE
    static constexpr u32 m_WIDTH_K  = 10;
    static constexpr u32 m_HEIGHT_K = 6;

    FontTileInfo m_FontTileInfo {};
};

class LanguageTileSet {
PUBLIC
    LanguageTileSet() = default;
    LanguageTileSet(LanguageTileSet&&);
    LanguageTileSet& operator=(LanguageTileSet&& other) = delete;

    const FontTileInfo& GetFontTileInfo(u32 size, u0* msdfFontHandle);

    std::set<u32> charset;
    u32 firstSymbol = 0, lastSymbol = 0;
PRIVATE
    std::unordered_map<u32, std::unique_ptr<FontTile>> m_Tiles;
};

class LangId {
PUBLIC
    static constexpr i32 RU  = 1 << 0;
    static constexpr i32 ENG = 1 << 1;

    static constexpr std::array<i32, 2> langIds {
        RU, ENG
    };
};

class LanguageFactory {
PUBLIC
    static LanguageFactory& Get();
    u0 AddLang(i32 langId, std::function<LanguageTileSet()> func);
    LanguageTileSet CreateTile(i32 langId);
private:
    LanguageFactory();

    std::unordered_map<i32, std::function<LanguageTileSet()>> m_Tiles;
};

class Font {
PUBLIC
    Font(const char* filePath = "", i32 lang = LangId::ENG);
    Font(const Font&) = default;
    Font(Font&&) = delete;
    ~Font();

    CharTileInfo GetGlyph(char c, u32 size) const;

    Font& operator=(const Font& other) = default;
    Font& operator=(Font&& other) = delete;
PRIVATE
    u0 _LoadLanguage(i32 lang);

    struct Impl;
    std::unique_ptr<Impl> m_Impl;

    std::unordered_map<i32, std::unique_ptr<LanguageTileSet>> m_LanguageTiles;
};


VLADLIB_NAMESPACE_CLOSE
