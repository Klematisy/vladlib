#include "ext/import-font.h"
#include "msdf-atlas-gen/msdf-atlas-gen.h"
#include "msdfgen-ext.h"
using namespace msdf_atlas;

#include "font_generator.h"

VLADLIB_NAMESPACE_OPEN

LanguageTileSet::LanguageTileSet(LanguageTileSet&& lts) {
    charset = std::move(lts.charset);
    m_Tiles = std::move(lts.m_Tiles);

    firstSymbol = lts.firstSymbol;
    lastSymbol = lts.lastSymbol;

    lts.firstSymbol = 0;
    lts.lastSymbol = 0;
}

const FontTileInfo& LanguageTileSet::GetFontTileInfo(u32 size, u0* msdfFontHandle) {
    if (m_Tiles.find(size) == m_Tiles.cend()) {
        m_Tiles[size] = std::make_unique<FontTile>();
        m_Tiles[size]->r_Size = size;
        m_Tiles[size]->CreateAtlas(charset, (msdfgen::FontHandle*)(msdfFontHandle));
    }

    return m_Tiles[size]->GetFontTileInfo();
}

VLADLIB_NAMESPACE_CLOSE
