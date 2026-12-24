#ifndef FR_EXTRUDE_H
#define FR_EXTRUDE_H
#include <fr_openmesh.h>

namespace FR {
    bool extrudeSelectedFaces(FrOpenMesh& mesh, float distance);
}
#endif
