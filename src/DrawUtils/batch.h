#pragma once

#include "environment.h"
#include "GraphicsAPI/common.h"
#include "entity.h"

#define VLADLIB_MAX_BATCH_COUNT 10'000

VLADLIB_NAMESPACE_OPEN

struct TexInfoConstRef;
u0 batchEntityToItem(const Entity& e, TexInfoConstRef& texInfo, gapi::RenderItem& item);
u0 clearItem(gapi::RenderItem& item);

VLADLIB_NAMESPACE_CLOSE
