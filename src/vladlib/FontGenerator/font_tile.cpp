#include "msdf-atlas-gen/msdf-atlas-gen.h"
#include "msdfgen-ext.h"

using namespace msdf_atlas;

#include "ext/import-font.h"
#include "vladlib/GraphicsAPI/graphics_api.h"
#include "font_generator.h"
#include "logger.h"

VLADLIB_NAMESPACE_OPEN

u0 FontTile::CreateAtlas(const std::set<u32>& chset, u0* msdfFontHandle) {
    i32 atlasWidth = (i32) (r_Size * m_WIDTH_K);
    i32 atlasHeight = (i32) (r_Size * m_HEIGHT_K);
    std::vector<GlyphGeometry> msdfGlyphs;

    Charset* charset = (Charset*)(&chset);

    FontGeometry fontGeometry(&msdfGlyphs);
    fontGeometry.loadCharset((msdfgen::FontHandle*)(msdfFontHandle), 1.0, *charset);
    const double maxCornerAngle = 3.0;
    for (GlyphGeometry &glyph : msdfGlyphs)
        glyph.edgeColoring(&msdfgen::edgeColoringSimple, maxCornerAngle, 0);

    TightAtlasPacker packer;
    packer.setDimensionsConstraint(DimensionsConstraint::SQUARE);
    packer.setMinimumScale(r_Size);
    packer.setPixelRange(4.0);
    packer.setMiterLimit(1.0);
    packer.pack(msdfGlyphs.data(), (i32) msdfGlyphs.size());

    packer.getDimensions(atlasWidth, atlasHeight);
    ImmediateAtlasGenerator<f32, 3, msdfGenerator, BitmapAtlasStorage<byte, 3>> generator(atlasWidth, atlasHeight);
    GeneratorAttributes attributes;
    generator.setAttributes(attributes);
    generator.setThreadCount(4);
    generator.generate(msdfGlyphs.data(), (i32) msdfGlyphs.size());

    m_FontTileInfo.glyphs.resize(msdfGlyphs.size());
    for (u32 i = 0; i < msdfGlyphs.size(); i++) {
        f64 l,b,r,t;

        msdfGlyphs[i].getQuadPlaneBounds(l,b,r,t);
        m_FontTileInfo.glyphs[i].planeBounds = {(f32)l, (f32)b, (f32)r, (f32)t};

        msdfGlyphs[i].getQuadAtlasBounds(l,b,r,t);
        m_FontTileInfo.glyphs[i].atlasBounds = {(f32)l, (f32)b, (f32)r, (f32)t};

        m_FontTileInfo.glyphs[i].advance = msdfGlyphs[i].getAdvance();
    }

    msdfgen::BitmapConstRef<byte, 3> atlas = generator.atlasStorage();

    Range bitmap(atlasWidth * atlasHeight * 4);

    i32 k = 0;
    for (i32 i = 0; i < bitmap.r_Capacity; i+=4, k++) {
        bitmap.data[i]     = atlas.pixels[i - k];
        bitmap.data[i + 1] = atlas.pixels[i - k + 1];
        bitmap.data[i + 2] = atlas.pixels[i - k + 2];

        if (bitmap.data[i] || bitmap.data[i + 1] || bitmap.data[i + 2])
            bitmap.data[i + 3] = 255;
    }

   // stbi_write_png("atlas.png", bitmap.r_Capacity,
   //                bitmap.data(), atlasWidth * 4);

    m_FontTileInfo.tex.Init(atlasWidth, atlasHeight, 4, std::move(bitmap));
    m_FontTileInfo.tex.texParams = {
        .magFilter = gapi::TEXTURE_PARAM::LINEAR,
        .minFilter = gapi::TEXTURE_PARAM::LINEAR,
        .wrapS = gapi::TEXTURE_PARAM::CLAMP_TO_EDGE,
        .wrapT = gapi::TEXTURE_PARAM::CLAMP_TO_EDGE,
    };
}

const FontTileInfo& FontTile::GetFontTileInfo() const {
    if (m_FontTileInfo.glyphs.empty()) {
        LOGWARN("FONT TILE: Font tile is empty!");
    }
    return m_FontTileInfo;
}

VLADLIB_NAMESPACE_CLOSE
