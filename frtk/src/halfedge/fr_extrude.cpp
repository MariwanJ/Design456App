#include "fr_extrude.h"
#include <map>
#include <vector>

namespace FR {

    bool extrudeSelectedFaces(FrOpenMesh& mesh, float distance)
    {
        std::vector<FaceHandle> selected;
        for (auto f : mesh.faces())
            if (mesh.isFaceSelected(f) && !mesh.property(mesh.f_fake, f))
                selected.push_back(f);
        if (selected.empty())
            return false;

        mesh.updateFaceNormals();
        FrOpenMesh::Point direction(0, 0, 0);
        for (auto f : selected)
            direction += mesh.faceNormal(f) * static_cast<float>(mesh.faceArea(f));
        if (direction.norm() < 1e-12f)
            return false;               // e.g. the whole closed mesh is selected
        direction.normalize();
        const FrOpenMesh::Point offset = direction * distance;

        const FrOpenMesh backup = mesh;

        struct Cap { std::vector<VertexHandle> vertices; int region; };
        struct Side { VertexHandle a, b; };
        std::vector<Cap> caps;
        std::vector<Side> sides;
        std::map<VertexHandle, VertexHandle> copies;   // old -> new

        // 1. Collect everything before changing the topology
        for (auto f : selected) {
            Cap cap{ {}, mesh.getFaceRegion(f) };
            for (auto h : mesh.fh_range(f)) {
                const VertexHandle a = mesh.from_vertex_handle(h);
                const VertexHandle b = mesh.to_vertex_handle(h);
                if (!copies.count(a)) {
                    const VertexHandle v = mesh.add_vertex(mesh.point(a) + offset);
                    mesh.initializeVertex(v);
                    copies[a] = v;
                }
                cap.vertices.push_back(copies[a]);

                // Border of the selection: neighbor is missing or not extruded
                const FaceHandle n = mesh.face_handle(mesh.opposite_halfedge_handle(h));
                if (!n.is_valid() || !mesh.isFaceSelected(n) || mesh.property(mesh.f_fake, n))
                    sides.push_back({ a, b });
            }
            caps.push_back(cap);
        }

        // 2. Remove the old faces, keep the vertices for the side walls
        for (auto f : selected) {
            mesh.selectFace(f, false);
            mesh.delete_face(f, false);
        }

        auto fail = [&]() { mesh = backup; return false; };

        // 3. Side walls
        for (const auto& s : sides) {
            const FaceHandle f = mesh.add_face(
                std::vector<VertexHandle>{ s.a, s.b, copies[s.b], copies[s.a] });
            if (!f.is_valid())
                return fail();
            mesh.initializeFace(f);
        }

        // 4. Caps
        for (const auto& c : caps) {
            const FaceHandle f = mesh.add_face(c.vertices);
            if (!f.is_valid())
                return fail();
            mesh.initializeFace(f);
            mesh.setFaceRegion(f, c.region);
            mesh.selectFace(f, true);
        }

        // 5. Clean up (this renumbers handles)
        for (const auto& [oldVertex, newVertex] : copies)
            if (mesh.is_isolated(oldVertex))
                mesh.delete_vertex(oldVertex, false);
        mesh.garbage_collection();

        mesh.updateGeometry();
        mesh.markTopologyChanged();
        return true;
    }
}
