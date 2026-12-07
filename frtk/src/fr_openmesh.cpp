//
// This file is a part of the Open Source Design456App
// MIT License
//
// Copyright (c) 2026
//
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions:
//
// The above copyright notice and this permission notice shall be included in all
// copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
// SOFTWARE.
//
//  Author :Mariwan Jalal    mariwan.jalal@gmail.com
//
#include <fr_openmesh.h>
#include <fr_openmesh.h>

namespace FR
{
    // ============================================================
    // Constructor / Destructor
    // ============================================================

    FrOpenMesh::FrOpenMesh(MeshType type)
        : m_meshType(type)
    {
        // OpenMesh attributes required by the application.
        request_vertex_normals();
        request_face_normals();

        request_vertex_status();
        request_edge_status();
        request_face_status();

        addProperties();

        initializeProperties();
    }

    FrOpenMesh::~FrOpenMesh()
    {
        removeProperties();

        release_vertex_normals();
        release_face_normals();

        release_vertex_status();
        release_edge_status();
        release_face_status();
    }

    // ============================================================
    // Property management
    // ============================================================

    void FrOpenMesh::addProperties()
    {
        add_property(mesh_selected, "mesh:selected");

        add_property(v_selected, "vertex:selected");
        add_property(e_selected, "edge:selected");
        add_property(f_selected, "face:selected");
        add_property(h_selected, "halfedge:selected");

        add_property(v_fake, "vertex:fake");
        add_property(e_fake, "edge:fake");
        add_property(f_fake, "face:fake");

        add_property(f_region, "face:region");
    }

    void FrOpenMesh::removeProperties()
    {
        remove_property(mesh_selected);

        remove_property(v_selected);
        remove_property(e_selected);
        remove_property(f_selected);
        remove_property(h_selected);

        remove_property(v_fake);
        remove_property(e_fake);
        remove_property(f_fake);

        remove_property(f_region);
    }

    void FrOpenMesh::initializeProperties()
    {
        property(mesh_selected) = false;

        m_selectedVertexCount = 0;
        m_selectedEdgeCount = 0;
        m_selectedFaceCount = 0;

        for (auto v : vertices())
            initializeVertex(v);

        for (auto e : edges())
            initializeEdge(e);

        for (auto f : faces())
            initializeFace(f);

        for (auto h : halfedges())
            property(h_selected, h) = false;
    }

    void FrOpenMesh::initializeVertex(VertexHandle v)
    {
        if (!validVertex(v))
            return;

        property(v_selected, v) = false;
        property(v_fake, v) = false;
    }

    void FrOpenMesh::initializeEdge(EdgeHandle e)
    {
        if (!validEdge(e))
            return;

        property(e_selected, e) = false;
        property(e_fake, e) = false;
    }

    void FrOpenMesh::initializeFace(FaceHandle f)
    {
        if (!validFace(f))
            return;

        property(f_selected, f) = false;
        property(f_fake, f) = false;

        // -1 means that the face does not belong to a region.
        property(f_region, f) = -1;
    }

    void FrOpenMesh::initializeFakeFlags()
    {
        for (auto v : vertices())
            property(v_fake, v) = false;

        for (auto e : edges())
            property(e_fake, e) = false;

        for (auto f : faces())
            property(f_fake, f) = false;
    }

    // ============================================================
    // Handle validation
    // ============================================================

    bool FrOpenMesh::validVertex(VertexHandle v) const
    {
        return v.is_valid() &&
            is_valid_handle(v) &&
            !status(v).deleted();
    }

    bool FrOpenMesh::validEdge(EdgeHandle e) const
    {
        return e.is_valid() &&
            is_valid_handle(e) &&
            !status(e).deleted();
    }

    bool FrOpenMesh::validFace(FaceHandle f) const
    {
        return f.is_valid() &&
            is_valid_handle(f) &&
            !status(f).deleted();
    }

    bool FrOpenMesh::validHalfedge(HalfedgeHandle h) const
    {
        return h.is_valid() &&
            is_valid_handle(h) &&
            !status(h).deleted();
    }

    // ============================================================
    // Mesh state
    // ============================================================

    MeshType FrOpenMesh::meshType() const
    {
        return m_meshType;
    }

    bool FrOpenMesh::isFake() const
    {
        return m_meshType == MeshType::FAKE_MESH;
    }

    void FrOpenMesh::setFake(bool value)
    {
        const MeshType newType = value
            ? MeshType::FAKE_MESH
            : MeshType::REAL_MESH;

        if (m_meshType != newType)
        {
            m_meshType = newType;
        }
    }

    void FrOpenMesh::isFake(bool value)
    {
        setFake(value);
    }

    // ============================================================
    // Mesh selection
    // ============================================================

    void FrOpenMesh::selectMesh(bool selected)
    {
        if (property(mesh_selected) == selected)
            return;

        property(mesh_selected) = selected;

        markSelectionChanged();
    }

    void FrOpenMesh::toggleMeshSelection()
    {
        selectMesh(!isMeshSelected());
    }

    bool FrOpenMesh::isMeshSelected() const
    {
        return property(mesh_selected);
    }

    // ============================================================
    // Vertex selection
    // ============================================================

    void FrOpenMesh::selectVertex(VertexHandle v, bool selected)
    {
        if (!validVertex(v))
            return;

        const bool current = property(v_selected, v);

        if (current == selected)
            return;

        property(v_selected, v) = selected;

        if (selected)
            ++m_selectedVertexCount;
        else if (m_selectedVertexCount > 0)
            --m_selectedVertexCount;

        markSelectionChanged();
    }

    void FrOpenMesh::toggleVertexSelection(VertexHandle v)
    {
        if (!validVertex(v))
            return;

        selectVertex(v, !isVertexSelected(v));
    }

    bool FrOpenMesh::isVertexSelected(VertexHandle v) const
    {
        if (!validVertex(v))
            return false;

        return property(v_selected, v);
    }

    // ============================================================
    // Edge selection
    // ============================================================

    void FrOpenMesh::selectEdge(EdgeHandle e, bool selected)
    {
        if (!validEdge(e))
            return;

        const bool current = property(e_selected, e);

        if (current == selected)
            return;

        property(e_selected, e) = selected;

        if (selected)
            ++m_selectedEdgeCount;
        else if (m_selectedEdgeCount > 0)
            --m_selectedEdgeCount;

        markSelectionChanged();
    }

    void FrOpenMesh::toggleEdgeSelection(EdgeHandle e)
    {
        if (!validEdge(e))
            return;

        selectEdge(e, !isEdgeSelected(e));
    }

    bool FrOpenMesh::isEdgeSelected(EdgeHandle e) const
    {
        if (!validEdge(e))
            return false;

        return property(e_selected, e);
    }

    // ============================================================
    // Face selection
    // ============================================================

    void FrOpenMesh::selectFace(FaceHandle f, bool selected)
    {
        if (!validFace(f))
            return;

        const bool current = property(f_selected, f);

        if (current == selected)
            return;

        property(f_selected, f) = selected;

        if (selected)
            ++m_selectedFaceCount;
        else if (m_selectedFaceCount > 0)
            --m_selectedFaceCount;

        markSelectionChanged();
    }

    void FrOpenMesh::toggleFaceSelection(FaceHandle f)
    {
        if (!validFace(f))
            return;

        selectFace(f, !isFaceSelected(f));
    }

    bool FrOpenMesh::isFaceSelected(FaceHandle f) const
    {
        if (!validFace(f))
            return false;

        return property(f_selected, f);
    }

    // ============================================================
    // Halfedge selection
    // ============================================================

    void FrOpenMesh::selectHalfedge(
        HalfedgeHandle h,
        bool selected)
    {
        if (!validHalfedge(h))
            return;

        if (property(h_selected, h) == selected)
            return;

        property(h_selected, h) = selected;

        markSelectionChanged();
    }

    void FrOpenMesh::toggleHalfedgeSelection(HalfedgeHandle h)
    {
        if (!validHalfedge(h))
            return;

        selectHalfedge(h, !isHalfedgeSelected(h));
    }

    bool FrOpenMesh::isHalfedgeSelected(HalfedgeHandle h) const
    {
        if (!validHalfedge(h))
            return false;

        return property(h_selected, h);
    }

    void FrOpenMesh::toggleHalfeedgeSelection(HalfedgeHandle h)
    {
        toggleHalfedgeSelection(h);
    }

    // ============================================================
    // Selection information
    // ============================================================

    size_t FrOpenMesh::selectedVertexCount() const
    {
        return m_selectedVertexCount;
    }

    size_t FrOpenMesh::selectedEdgeCount() const
    {
        return m_selectedEdgeCount;
    }

    size_t FrOpenMesh::selectedFaceCount() const
    {
        return m_selectedFaceCount;
    }

    size_t FrOpenMesh::has_vert_sel() const
    {
        return selectedVertexCount();
    }

    size_t FrOpenMesh::has_edge_sel() const
    {
        return selectedEdgeCount();
    }

    size_t FrOpenMesh::has_face_sel() const
    {
        return selectedFaceCount();
    }

    void FrOpenMesh::clearAllSelections()
    {
        bool changed = isMeshSelected();

        property(mesh_selected) = false;

        m_selectedVertexCount = 0;
        m_selectedEdgeCount = 0;
        m_selectedFaceCount = 0;

        for (auto v : vertices())
        {
            if (property(v_selected, v))
                changed = true;

            property(v_selected, v) = false;
        }

        for (auto e : edges())
        {
            if (property(e_selected, e))
                changed = true;

            property(e_selected, e) = false;
        }

        for (auto f : faces())
        {
            if (property(f_selected, f))
                changed = true;

            property(f_selected, f) = false;
        }

        for (auto h : halfedges())
        {
            if (property(h_selected, h))
                changed = true;

            property(h_selected, h) = false;
        }

        if (changed)
            markSelectionChanged();
    }

    // ============================================================
    // Region assignment
    // ============================================================

    void FrOpenMesh::setFaceRegion(
        FaceHandle face,
        int regionID)
    {
        if (!validFace(face))
            return;

        if (property(f_region, face) == regionID)
            return;

        property(f_region, face) = regionID;

        // Region assignment changes logical mesh data,
        // but does not change topology or vertex positions.
        markGeometryChanged();
    }

    int FrOpenMesh::getFaceRegion(FaceHandle face) const
    {
        if (!validFace(face))
            return -1;

        return property(f_region, face);
    }

    bool FrOpenMesh::isFaceInRegion(
        FaceHandle face,
        int regionID) const
    {
        if (!validFace(face))
            return false;

        return property(f_region, face) == regionID;
    }

    // ============================================================
    // Topology queries
    // ============================================================

    bool FrOpenMesh::isBoundaryEdge(EdgeHandle edge) const
    {
        if (!validEdge(edge))
            return false;

        return is_boundary(edge);
    }

    bool FrOpenMesh::isBoundaryVertex(VertexHandle vertex) const
    {
        if (!validVertex(vertex))
            return false;

        return is_boundary(vertex);
    }

    bool FrOpenMesh::isBoundaryHalfedge(
        HalfedgeHandle halfedge) const
    {
        if (!validHalfedge(halfedge))
            return false;

        return is_boundary(halfedge);
    }

    size_t FrOpenMesh::vertexValence(VertexHandle vertex) const
    {
        if (!validVertex(vertex))
            return 0;

        return valence(vertex);
    }

    std::vector<FaceHandle> FrOpenMesh::adjacentFaces(
        FaceHandle face) const
    {
        std::vector<FaceHandle> result;

        if (!validFace(face))
            return result;

        for (auto heh : fh_range(face))
        {
            const auto opposite = opposite_halfedge_handle(heh);
            const auto neighbor = face_handle(opposite);

            if (validFace(neighbor))
                result.push_back(neighbor);
        }

        return result;
    }

    std::vector<EdgeHandle> FrOpenMesh::adjacentEdges(
        FaceHandle face) const
    {
        std::vector<EdgeHandle> result;

        if (!validFace(face))
            return result;

        for (auto heh : fh_range(face))
        {
            result.push_back(edge_handle(heh));
        }

        return result;
    }

    std::vector<VertexHandle> FrOpenMesh::adjacentVertices(
        FaceHandle face) const
    {
        std::vector<VertexHandle> result;

        if (!validFace(face))
            return result;

        for (auto vh : fv_range(face))
        {
            result.push_back(vh);
        }

        return result;
    }

    // ============================================================
    // Manifold validation
    // ============================================================

    bool FrOpenMesh::isManifold() const
    {
        for (auto vh : vertices())
        {
            if (!is_manifold(vh))
                return false;
        }

        return true;
    }

    bool FrOpenMesh::validateMesh() const
    {
        // Check vertex positions.
        for (auto vh : vertices())
        {
            if (!validVertex(vh))
                continue;

            const Point& p = point(vh);

            if (!std::isfinite(static_cast<double>(p[0])) ||
                !std::isfinite(static_cast<double>(p[1])) ||
                !std::isfinite(static_cast<double>(p[2])))
            {
                return false;
            }
        }

        // Every polygon must have at least three vertices.
        for (auto fh : faces())
        {
            if (!validFace(fh))
                continue;

            size_t count = 0;

            for (auto vh : fv_range(fh))
            {
                if (!validVertex(vh))
                    return false;

                ++count;
            }

            if (count < 3)
                return false;
        }

        // Reject non-manifold vertices.
        return isManifold();
    }

    // ============================================================
    // Geometry helpers
    // ============================================================

    FrOpenMesh::Point FrOpenMesh::faceCenter(
        FaceHandle face) const
    {
        Point center(0.0, 0.0, 0.0);

        if (!validFace(face))
            return center;

        size_t count = 0;

        for (auto vh : fv_range(face))
        {
            center += point(vh);
            ++count;
        }

        if (count == 0)
            return center;

        center /= static_cast<double>(count);

        return center;
    }

    FrOpenMesh::Normal FrOpenMesh::faceNormal(
        FaceHandle face) const
    {
        if (!validFace(face))
            return Normal(0.0, 0.0, 0.0);

        return normal(face);
    }

    double FrOpenMesh::faceArea(FaceHandle face) const
    {
        if (!validFace(face))
            return 0.0;

        std::vector<Point> points;

        for (auto vh : fv_range(face))
            points.push_back(point(vh));

        if (points.size() < 3)
            return 0.0;

        // Triangulate as a fan around the first vertex.
        // This does not change the actual mesh topology.

        const Point& p0 = points[0];

        double area = 0.0;

        for (size_t i = 1; i + 1 < points.size(); ++i)
        {
            Point a = points[i] - p0;
            Point b = points[i + 1] - p0;

            Point cross = OpenMesh::cross(a, b);

            area += 0.5 * std::sqrt(cross.sqrnorm());
        }

        return area;
    }

    // ============================================================
    // Normal updates
    // ============================================================

    void FrOpenMesh::updateFaceNormals()
    {
        for (auto fh : faces())
        {
            if (!validFace(fh))
                continue;

            std::vector<Point> points;

            for (auto vh : fv_range(fh))
                points.push_back(point(vh));

            if (points.size() < 3)
            {
                set_normal(fh, Normal(0.0, 0.0, 0.0));
                continue;
            }

            Point n(0.0, 0.0, 0.0);

            const Point& p0 = points[0];

            for (size_t i = 1; i + 1 < points.size(); ++i)
            {
                n += OpenMesh::cross(
                    points[i] - p0,
                    points[i + 1] - p0
                );
            }

            const double length =
                std::sqrt(n.sqrnorm());

            if (length > std::numeric_limits<double>::epsilon())
                n /= length;
            else
                n = Point(0.0, 0.0, 0.0);

            set_normal(fh, n);
        }
    }

    void FrOpenMesh::updateVertexNormals()
    {
        for (auto vh : vertices())
        {
            if (!validVertex(vh))
                continue;

            Point n(0.0, 0.0, 0.0);

            for (auto fh : vf_range(vh))
            {
                if (validFace(fh))
                    n += normal(fh);
            }

            const double length =
                std::sqrt(n.sqrnorm());

            if (length > std::numeric_limits<double>::epsilon())
                n /= length;
            else
                n = Point(0.0, 0.0, 0.0);

            set_normal(vh, n);
        }
    }

    void FrOpenMesh::updateGeometry()
    {
        updateFaceNormals();
        updateVertexNormals();

        markGeometryChanged();
    }

    // ============================================================
    // Coplanarity test
    // ============================================================

    bool FrOpenMesh::areFacesCoplanar(
        FaceHandle f0,
        FaceHandle f1,
        double normalTolerance,
        double distanceTolerance) const
    {
        if (!validFace(f0) || !validFace(f1))
            return false;

        if (normalTolerance < 0.0 || distanceTolerance < 0.0)
            return false;

        std::vector<Point> p0;
        std::vector<Point> p1;

        for (auto vh : fv_range(f0))
            p0.push_back(point(vh));

        for (auto vh : fv_range(f1))
            p1.push_back(point(vh));

        if (p0.size() < 3 || p1.size() < 3)
            return false;

        // Calculate polygon normal using triangle fan.
        auto calculateNormal =
            [](const std::vector<Point>& points) -> Point
            {
                Point n(0.0, 0.0, 0.0);

                const Point& origin = points[0];

                for (size_t i = 1; i + 1 < points.size(); ++i)
                {
                    n += OpenMesh::cross(
                        points[i] - origin,
                        points[i + 1] - origin
                    );
                }

                const double length =
                    std::sqrt(n.sqrnorm());

                if (length <= std::numeric_limits<double>::epsilon())
                    return Point(0.0, 0.0, 0.0);

                n /= length;

                return n;
            };

        Point n0 = calculateNormal(p0);
        Point n1 = calculateNormal(p1);

        if (n0.sqrnorm() == 0.0 || n1.sqrnorm() == 0.0)
            return false;

        // Parallel normals, including opposite winding.
        const double alignment =
            std::abs(static_cast<double>(n0 | n1));

        if (1.0 - alignment > normalTolerance)
            return false;

        // Check every vertex of both polygons against
        // the plane defined by the first polygon.

        const Point& origin = p0[0];

        for (const Point& p : p0)
        {
            const double distance =
                std::abs(static_cast<double>(n0 | (p - origin)));

            if (distance > distanceTolerance)
                return false;
        }

        for (const Point& p : p1)
        {
            const double distance =
                std::abs(static_cast<double>(n0 | (p - origin)));

            if (distance > distanceTolerance)
                return false;
        }

        return true;
    }

    bool FrOpenMesh::areCoplanar(
        const FrOpenMesh& mesh,
        FaceHandle f0,
        FaceHandle f1,
        double normalTolerance,
        double distanceTolerance) const
    {
        // Preserve the old API while allowing comparisons
        // against faces belonging to another mesh.

        if (&mesh == this)
        {
            return areFacesCoplanar(
                f0,
                f1,
                normalTolerance,
                distanceTolerance
            );
        }

        return mesh.areFacesCoplanar(
            f0,
            f1,
            normalTolerance,
            distanceTolerance
        );
    }

    // ============================================================
    // Version tracking
    // ============================================================

    uint64_t FrOpenMesh::topologyVersion() const
    {
        return m_topologyVersion;
    }

    uint64_t FrOpenMesh::geometryVersion() const
    {
        return m_geometryVersion;
    }

    uint64_t FrOpenMesh::selectionVersion() const
    {
        return m_selectionVersion;
    }

    void FrOpenMesh::markTopologyChanged()
    {
        ++m_topologyVersion;

        // Topology changes can also invalidate GPU geometry buffers.
        ++m_geometryVersion;

        // Recalculate selection counts because elements may
        // have been deleted or garbage-collected.

        m_selectedVertexCount = 0;
        m_selectedEdgeCount = 0;
        m_selectedFaceCount = 0;

        for (auto vh : vertices())
        {
            if (validVertex(vh) && property(v_selected, vh))
                ++m_selectedVertexCount;
        }

        for (auto eh : edges())
        {
            if (validEdge(eh) && property(e_selected, eh))
                ++m_selectedEdgeCount;
        }

        for (auto fh : faces())
        {
            if (validFace(fh) && property(f_selected, fh))
                ++m_selectedFaceCount;
        }
    }

    void FrOpenMesh::markGeometryChanged()
    {
        ++m_geometryVersion;
    }

    void FrOpenMesh::markSelectionChanged()
    {
        ++m_selectionVersion;
    }
    Fr_Region& FrOpenMesh::createRegion(const std::string& name)
    {
        const int id = m_nextRegionId++;

        m_regions.emplace_back(id, name);

        return m_regions.back();
    }
    Fr_Region* FrOpenMesh::getRegion(int id)
    {
        for (auto& region : m_regions)
        {
            if (region.getId() == id)
                return &region;
        }
        return nullptr;
    }

    const std::vector<Fr_Region>& FrOpenMesh::getRegions() const
    {
        return m_regions;
    }
} // namespace FR