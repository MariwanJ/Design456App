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

#include "fr_openmesh.h"

namespace FR
{
    Fr_Region::Fr_Region(int id, const std::string& name) : m_id(id), m_name(name)
    {
    }

    int Fr_Region::getId() const
    {
        return m_id;
    }

    const std::string& Fr_Region::getName() const
    {
        return m_name;
    }

    void Fr_Region::setName(const std::string& name)
    {
        m_name = name;
    }

    void Fr_Region::addFace(FaceHandle face)
    {
        if (!face.is_valid())
            return;

        // Avoid adding the same face twice.
        if (containsFace(face))
            return;

        m_faces.push_back(face);
    }

    void Fr_Region::removeFace(FaceHandle face)
    {
        auto it = std::find(
            m_faces.begin(),
            m_faces.end(),
            face
        );

        if (it != m_faces.end())
            m_faces.erase(it);
    }

    bool Fr_Region::containsFace(FaceHandle face) const
    {
        return std::find(
            m_faces.begin(),
            m_faces.end(),
            face
        ) != m_faces.end();
    }

    const std::vector<FaceHandle>&
        Fr_Region::getFaces() const
    {
        return m_faces;
    }

    // ==========================================
    // Fr_RegionManager
    // ==========================================

    Fr_Region& Fr_RegionManager::createRegion(const std::string& name)
    {
        const int id = m_nextId++;

        m_regions.emplace_back(id, name);

        return m_regions.back();
    }

    bool Fr_RegionManager::removeRegion(int id)
    {
        auto it = std::find_if(
            m_regions.begin(),
            m_regions.end(),
            [id](const Fr_Region& region)
            {
                return region.getId() == id;
            }
        );

        if (it == m_regions.end())
            return false;

        m_regions.erase(it);

        return true;
    }

    Fr_Region* Fr_RegionManager::getRegion(int id)
    {
        for (auto& region : m_regions)
        {
            if (region.getId() == id)
                return &region;
        }

        return nullptr;
    }

    const Fr_Region* Fr_RegionManager::getRegion(int id) const
    {
        for (const auto& region : m_regions)
        {
            if (region.getId() == id)
                return &region;
        }

        return nullptr;
    }

    const std::vector<Fr_Region>&
        Fr_RegionManager::getRegions() const
    {
        return m_regions;
    }
}