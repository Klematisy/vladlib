#include <utility>
#include <functional>
#include <set>

#include "font_generator.h"
#include "logger.h"

#include "msdf-atlas-gen/msdf-atlas-gen.h"
#include "msdfgen-ext.h"
using namespace msdf_atlas;

VLADLIB_NAMESPACE_OPEN

static LanguageFactory& s_factory = LanguageFactory::Get();

struct Font::Impl {
    msdfgen::FreetypeHandle* ft = msdfgen::initializeFreetype();
    msdfgen::FontHandle* font = nullptr;
};


LanguageFactory::LanguageFactory() {
    AddLang(LangId::RU, std::function<LanguageTileSet()>([]() {
        LanguageTileSet lts;
        lts.firstSymbol = 1040;
        lts.lastSymbol = 1105;
        for (i32 i = lts.firstSymbol; i < lts.lastSymbol; i++) {
            lts.charset.insert(i);
        }
        return lts;
    }));

    AddLang(LangId::ENG, std::function<LanguageTileSet()>([]() {
        LanguageTileSet lts;
        lts.firstSymbol = 32;
        lts.lastSymbol = 122;
        for (i32 i = lts.firstSymbol; i < lts.lastSymbol; i++) {
            lts.charset.insert(i);
        }
        return lts;
    }));
}

LanguageFactory& LanguageFactory::Get() {
    static LanguageFactory lf;
    return lf;
}

u0 LanguageFactory::AddLang(i32 langId, std::function<LanguageTileSet()> func) {
    if (m_Tiles.find(langId) != m_Tiles.cend()) {
        LOGERR("FONT: THIS FONT ALREADY EXISTS");
        return;
    }

    m_Tiles[langId] = std::move(func);
}

LanguageTileSet LanguageFactory::CreateTile(i32 langId) {
    if (m_Tiles.find(langId) == m_Tiles.cend()) {
        LOGFATAL("FONT: ERROR WITH FONT CREATING");
        m_Tiles.begin()->second(); // LanguageFactory always not empty
    }

    return m_Tiles[langId]();
}

Font::Font(const char* filePath, i32 lang) {
    using namespace std::string_literals;
    m_Impl = std::make_unique<Font::Impl>();
    
    m_Impl->font = msdfgen::loadFont(m_Impl->ft, filePath);
    if (m_Impl->font) {
        LOGINF("FONT: The font '"s + filePath + "' has loaded!");
    } else {
        LOGERR("FONT: The font '"s + "' hasn't loaded!");
        return;
    }

    if (!m_Impl->font) {
        LOGERR("FONT: The font '"s + "' hasn't loaded! SetLanguages(i32 lang) will abort");
        return;
    }

    for (i32 id : LangId::langIds) {
        if ((id & lang) == 0) continue;
        _LoadLanguage(lang);
    }
}


u0 Font::_LoadLanguage(i32 langId) {
    bool idExists = m_LanguageTiles.find(langId) != m_LanguageTiles.cend();

    if (!idExists) {
        m_LanguageTiles[langId] = std::make_unique<LanguageTileSet>(
            s_factory.CreateTile(langId)
        );
    }
}

Font::~Font() {
    msdfgen::destroyFont(m_Impl->font);
    msdfgen::deinitializeFreetype(m_Impl->ft);
}

CharTileInfo Font::GetGlyph(char c, u32 size) const {
    for (auto& it : m_LanguageTiles) {
        auto& lang = it.second;
        char fs = lang->firstSymbol;
        char ls = lang->lastSymbol;

        if (fs <= c && c <= ls) {
            const auto& info = lang->GetFontTileInfo(size, (u0*)(m_Impl->font));
            return {&info.glyphs[c - fs], &info.tex};
        }
    }

    LOGWARN("FONT_GETGLYPH: This language doesn't exist!");
    return {};
}

VLADLIB_NAMESPACE_CLOSE
