#pragma once

#include "mesh.h"
#include "transform.h"
#include "material.h"

VLADLIB_NAMESPACE_OPEN
GEOM_NAMESPACE_OPEN

struct Entity {
PUBLIC
    Mesh mesh;
    Transform transform;
    Material material;
};

GEOM_NAMESPACE_CLOSE
VLADLIB_NAMESPACE_CLOSE
