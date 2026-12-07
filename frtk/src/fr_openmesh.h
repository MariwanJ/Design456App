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
#ifndef FR_OPENMESH_H
#define FR_OPENMESH_H

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

#include <frtk.h>
#include <OpenMesh/Core/Mesh/PolyMesh_ArrayKernelT.hh>
#include <OpenMesh/Core/IO/MeshIO.hh>

namespace FR
{
    // ------------------------------------------------------------
    // OpenMesh handle aliases
    // ------------------------------------------------------------

    using MeshHandle = OpenMesh::MeshHandle;
    using FaceHandle = OpenMesh::FaceHandle;
    using EdgeHandle = OpenMesh::EdgeHandle;
    using VertexHandle = OpenMesh::VertexHandle;
    using HalfedgeHandle = OpenMesh::HalfedgeHandle;

    // ------------------------------------------------------------
    // Mesh type
    // ------------------------------------------------------------

    enum class MeshType
    {
        REAL_MESH,
        FAKE_MESH
    };

    // ------------------------------------------------------------
    // Region (must be complete before FrOpenMesh)
    // ------------------------------------------------------------

    class Fr_Region
    {
    public:
        Fr_Region(int id, const std::string& name);
        int getId() const;

        const std::string& getName() const;

        void setName(const std::string& name);

        void addFace(FaceHandle face);
        void removeFace(FaceHandle face);

        bool containsFace(FaceHandle face) const;

        const std::vector<FaceHandle>& getFaces() const;

    private:
        int m_id;
        std::string m_name;

        std::vector<FaceHandle> m_faces;
    };

    // ------------------------------------------------------------
    // Region Manager
    // ------------------------------------------------------------

    class Fr_RegionManager
    {
    public:
        Fr_Region& createRegion(const std::string& name);
        bool removeRegion(int id);

        Fr_Region* getRegion(int id);
        const Fr_Region* getRegion(int id) const;

        const std::vector<Fr_Region>& getRegions() const;

    private:
        std::vector<Fr_Region> m_regions;
        int m_nextId = 0;
    };

    // ------------------------------------------------------------
    // FrOpenMesh
    //
    // Application-level OpenMesh wrapper.
    //
    // Responsibilities:
    // - Mesh topology
    // - Mesh geometry
    // - Element selection
    // - Face region assignment
    // - Mesh properties
    // - Topology queries
    //
    // Rendering and modeling operations are separate.
    // ------------------------------------------------------------

    class FrOpenMesh : public OpenMesh::PolyMesh_ArrayKernelT<>
    {
    public:

        using BaseMesh = OpenMesh::PolyMesh_ArrayKernelT<>;

        // --------------------------------------------------------
        // Constructor / Destructor / Copy
        // --------------------------------------------------------

        explicit FrOpenMesh(
            MeshType type = MeshType::REAL_MESH
        );

        ~FrOpenMesh();

        FrOpenMesh(const FrOpenMesh&) = default;
        FrOpenMesh& operator=(const FrOpenMesh&) = default;

        // --------------------------------------------------------
        // Region management
        // --------------------------------------------------------

        Fr_Region& createRegion(const std::string& name);
        Fr_Region* getRegion(int id);
        bool removeRegion(int id);

        const std::vector<Fr_Region>& getRegions() const;

        // --------------------------------------------------------
        // Properties
        // --------------------------------------------------------

        OpenMesh::MPropHandleT<bool> mesh_selected;

        OpenMesh::VPropHandleT<bool> v_selected;
        OpenMesh::EPropHandleT<bool> e_selected;
        OpenMesh::FPropHandleT<bool> f_selected;
        OpenMesh::HPropHandleT<bool> h_selected;

        OpenMesh::VPropHandleT<bool> v_fake;
        OpenMesh::EPropHandleT<bool> e_fake;
        OpenMesh::FPropHandleT<bool> f_fake;
        OpenMesh::MPropHandleT<bool> m_fake;

        // Face-to-region assignment.
        // -1 means no region.
        OpenMesh::FPropHandleT<int> f_region;

        // --------------------------------------------------------
        // Mesh state
        // --------------------------------------------------------

        MeshType meshType() const;

        bool isFake() const;
        void setFake(bool value);

        // Compatibility with previous API.
        void isFake(bool value);

        // --------------------------------------------------------
        // Property initialization
        // --------------------------------------------------------

        void initializeProperties();
        void initializeFakeFlags();

        void initializeVertex(VertexHandle v);
        void initializeEdge(EdgeHandle e);
        void initializeFace(FaceHandle f);

        // --------------------------------------------------------
        // Mesh selection
        // --------------------------------------------------------

        void selectMesh(bool selected);
        void toggleMeshSelection();

        bool isMeshSelected() const;

        // --------------------------------------------------------
        // Vertex selection
        // --------------------------------------------------------

        void selectVertex(VertexHandle v, bool selected);
        void toggleVertexSelection(VertexHandle v);

        bool isVertexSelected(VertexHandle v) const;

        // --------------------------------------------------------
        // Edge selection
        // --------------------------------------------------------

        void selectEdge(EdgeHandle e, bool selected);
        void toggleEdgeSelection(EdgeHandle e);

        bool isEdgeSelected(EdgeHandle e) const;

        // --------------------------------------------------------
        // Face selection
        // --------------------------------------------------------

        void selectFace(FaceHandle f, bool selected);
        void toggleFaceSelection(FaceHandle f);

        bool isFaceSelected(FaceHandle f) const;

        // --------------------------------------------------------
        // Halfedge selection
        // --------------------------------------------------------

        void selectHalfedge(HalfedgeHandle h, bool selected);
        void toggleHalfedgeSelection(HalfedgeHandle h);

        bool isHalfedgeSelected(HalfedgeHandle h) const;

        // Compatibility with previous spelling.
        void toggleHalfeedgeSelection(HalfedgeHandle h);

        // --------------------------------------------------------
        // Selection information
        // --------------------------------------------------------

        size_t selectedVertexCount() const;
        size_t selectedEdgeCount() const;
        size_t selectedFaceCount() const;

        // Compatibility with previous API.
        size_t has_vert_sel() const;
        size_t has_edge_sel() const;
        size_t has_face_sel() const;

        void clearAllSelections();

        // --------------------------------------------------------
        // Region assignment
        // --------------------------------------------------------

        void setFaceRegion(FaceHandle face, int regionID);

        int getFaceRegion(FaceHandle face) const;

        bool isFaceInRegion(
            FaceHandle face,
            int regionID
        ) const;

        // --------------------------------------------------------
        // Topology queries
        // --------------------------------------------------------

        bool isBoundaryEdge(EdgeHandle edge) const;

        bool isBoundaryVertex(VertexHandle vertex) const;

        bool isBoundaryHalfedge(HalfedgeHandle halfedge) const;

        size_t vertexValence(VertexHandle vertex) const;

        std::vector<FaceHandle> adjacentFaces(FaceHandle face) const;

        std::vector<EdgeHandle> adjacentEdges(FaceHandle face) const;

        std::vector<VertexHandle> adjacentVertices(FaceHandle face) const;

        bool isManifold() const;

        bool validateMesh() const;

        // --------------------------------------------------------
        // Geometry
        // --------------------------------------------------------

        Point faceCenter(FaceHandle face) const;

        Normal faceNormal(FaceHandle face) const;

        double faceArea(FaceHandle face) const;

        void updateFaceNormals();

        void updateVertexNormals();

        void updateGeometry();

        // --------------------------------------------------------
        // Geometric tests
        // --------------------------------------------------------

        bool areFacesCoplanar(
            FaceHandle f0,
            FaceHandle f1,
            double normalTolerance = 1e-6,
            double distanceTolerance = 1e-5
        ) const;

        // Compatibility with previous API.
        bool areCoplanar(
            const FrOpenMesh& mesh,
            FaceHandle f0,
            FaceHandle f1,
            double normalTolerance = 1e-6,
            double distanceTolerance = 1e-5
        ) const;

        // --------------------------------------------------------
        // Version tracking
        // --------------------------------------------------------

        uint64_t topologyVersion() const;

        uint64_t geometryVersion() const;

        uint64_t selectionVersion() const;

        void markTopologyChanged();

        void markGeometryChanged();

        void markSelectionChanged();

    private:

        // --------------------------------------------------------
        // Internal state
        // --------------------------------------------------------

        MeshType m_meshType;

        size_t m_selectedVertexCount = 0;
        size_t m_selectedEdgeCount = 0;
        size_t m_selectedFaceCount = 0;

        uint64_t m_topologyVersion = 0;
        uint64_t m_geometryVersion = 0;
        uint64_t m_selectionVersion = 0;

        // --------------------------------------------------------
        // Internal validation
        // --------------------------------------------------------

        bool validVertex(VertexHandle v) const;

        bool validEdge(EdgeHandle e) const;

        bool validFace(FaceHandle f) const;

        bool validHalfedge(HalfedgeHandle h) const;

        // --------------------------------------------------------
        // Property management
        // --------------------------------------------------------

        void addProperties();

        void removeProperties();

        // All logical regions belonging to this mesh
        std::vector<Fr_Region> m_regions;

        int m_nextRegionId = 0;
    };

    // ------------------------------------------------------------
    // Application alias
    // ------------------------------------------------------------

    using MyMesh_t = FrOpenMesh;

} // namespace FR

#endif // FR_OPENMESH_H