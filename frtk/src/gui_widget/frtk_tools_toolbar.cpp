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

#include <gui_widget/frtk_main_toolbar.h>
#include <gui_widget/frtk_toolbar_vwin.h>
#include <gui_widget/frtk_multi_toolbar_vwin.h>
#include <gui_widget/frtk_toggle_button.h>
#include <fr_file_dialog.h>
#include <fr_window.h>
#include <gui_widget/frtk_window.h>
namespace FR {
    /*
      TOOLBARS CALLBACKS
    */
    void Fr_Window::toolsToolbar_callback(size_t index, void* data) {
        std::shared_ptr<Fr_Window> win = Fr_Window::getFr_Window();
        switch (index) {
            // TOOLS
        case FR_TOOLS_EXTRUDE: {
        } break;
        case FR_TOOLS_EXTRACT: {
        } break;
        case FR_TOOLS_COMBINE_FACES: {
        } break;
        case FR_TOOLS_DIRECT_SCALE: {
        } break;
        case FR_TOOLS_ARC3POINTS: {
        } break;
        case FR_TOOLS_ARC_FACE6POINTS: {
        } break;
        case FR_TOOLS_INTERSECT: {
        } break;
        case FR_TOOLS_JOIN_LINES: {
        } break;
        case FR_TOOLS_LOFT: {
        } break;
        case FR_TOOLS_LOFT_BETWEEN_FACES: {
        } break;
        case FR_TOOLS_POCKET: {
        } break;
        case FR_TOOLS_SUBTRACT_FACE: {
        } break;
        case FR_TOOLS_SURFACE: {
        } break;
        case FR_TOOLS_REMOVE_EDGE: {
        } break;
        case FR_TOOLS_SIMPLIFIED_FACE: {
        } break;
        case FR_TOOLS_SMARTSCALE: {
        } break;
        case FR_TOOLS_SMART_ALIGNMENT: {
        } break;
        case FR_TOOLS_SPLIT_OBJECT: {
        } break;
        case FR_TOOLS_MAGNET: {
        } break;
        case FR_TOOLS_GROUP: {
        } break;
        case FR_TOOLS_POLAR_PATTERN: {
        } break;
        case FR_TOOLS_MERGE: {
        } break;
        case FR_TOOLS_FILLET: {
        } break;
        case FR_TOOLS_STAR: {
        } break;
        case FR_TOOLS_GRIDSIZE_POINT_FIVE: {
        } break;
        case FR_TOOLS_GRIDSIZE_POINT_ONE: {
        } break;
        case FR_TOOLS_GRIDSIZE_ONE: {
        } break;
        case FR_TOOLS_GRIDSIZE_TWO: {
        } break;
        case FR_TOOLS_GRIDSIZE_THREE: {
        } break;
        case FR_TOOLS_GRIDSIZE_FOUR: {
        } break;
        case FR_TOOLS_GRIDSIZE_FIVE: {
        } break;
        case FR_TOOLS_GRIDSIZE_SIX: {
        } break;
        case FR_TOOLS_GRIDSIZE_SEVEN: {
        } break;
        case FR_TOOLS_GRIDSIZE_EIGHT: {
        } break;
        case FR_TOOLS_GRIDSIZE_NINE: {
        } break;
        case FR_TOOLS_GRIDSIZE_TEN: {
        } break;
        case FR_TOOLS_GRIDSIZE_TWENTY: {
        } break;
        case FR_TOOLS_GRIDSIZE_THIRTY: {
        } break;
        case FR_TOOLS_GRIDSIZE_FORTY: {
        } break;
        case FR_TOOLS_GRIDSIZE_FIFTY: {
        } break;
        case FR_TOOLS_GRIDSIZE_SIXTY: {
        } break;
        case FR_TOOLS_GRIDSIZE_SEVENTY: {
        } break;
        case FR_TOOLS_GRIDSIZE_EIGHTY: {
        } break;
        case FR_TOOLS_GRIDSIZE_NINETY: {
        } break;
        case FR_TOOLS_GRIDSIZE_ONE_HUNDRED: {
        } break;
        }
    }

    std::shared_ptr<Frtk_ToolBarVwin> Fr_Window::createToolsToolbar() {
        std::vector<toolbBTN_t> tools1 = {
            // TOOLS
           { "Extrude",
             "Extrude",
             { FRTK_TOOLBAR_BUTTON_HEGHT,FRTK_TOOLBAR_BUTTON_HEGHT },
             iconPath + "/32x32/" + "extrude.png",
             [this](Frtk_Widget& w) { this->mainToolbar_callback(FR_TOOLS_EXTRUDE); },
             FRTK_UP_BOX,
             "",
           },
           { "Extract",
             "Extract",
             { FRTK_TOOLBAR_BUTTON_HEGHT,FRTK_TOOLBAR_BUTTON_HEGHT },
             iconPath + "/32x32/" + "extract.png",
             [this](Frtk_Widget& w) { this->mainToolbar_callback(FR_TOOLS_EXTRACT); },
             FRTK_UP_BOX,
             "",
           },
           { "CombineFaces",
             "CombineFaces",
             { FRTK_TOOLBAR_BUTTON_HEGHT,FRTK_TOOLBAR_BUTTON_HEGHT },
             iconPath + "/32x32/" + "combine_faces.png",
             [this](Frtk_Widget& w) { this->mainToolbar_callback(FR_TOOLS_COMBINE_FACES); },
             FRTK_UP_BOX,
             "",
           },
           { "DirectScale",
             "DirectScale",
             { FRTK_TOOLBAR_BUTTON_HEGHT,FRTK_TOOLBAR_BUTTON_HEGHT },
             iconPath + "/32x32/" + "direct_scale.png",
             [this](Frtk_Widget& w) { this->mainToolbar_callback(FR_TOOLS_DIRECT_SCALE); },
             FRTK_UP_BOX,
             "",
           },
           { "Arc3points",
             "Arc3points",
             { FRTK_TOOLBAR_BUTTON_HEGHT,FRTK_TOOLBAR_BUTTON_HEGHT },
             iconPath + "/32x32/" + "arc3points.png",
             [this](Frtk_Widget& w) { this->mainToolbar_callback(FR_TOOLS_ARC3POINTS); },
             FRTK_UP_BOX,
             "",
           },
           { "ArcFace6points",
             "ArcFace6points",
             { FRTK_TOOLBAR_BUTTON_HEGHT,FRTK_TOOLBAR_BUTTON_HEGHT },
             iconPath + "/32x32/" + "arc_face6points.png",
             [this](Frtk_Widget& w) { this->mainToolbar_callback(FR_TOOLS_ARC_FACE6POINTS); },
             FRTK_UP_BOX,
             "",
           },
           { "Intersect",
             "Intersect",
             { FRTK_TOOLBAR_BUTTON_HEGHT,FRTK_TOOLBAR_BUTTON_HEGHT },
             iconPath + "/32x32/" + "intersect.png",
             [this](Frtk_Widget& w) { this->mainToolbar_callback(FR_TOOLS_INTERSECT); },
             FRTK_UP_BOX,
             "",
           },
           { "JoinLines",
             "JoinLines",
             { FRTK_TOOLBAR_BUTTON_HEGHT,FRTK_TOOLBAR_BUTTON_HEGHT },
             iconPath + "/32x32/" + "join_lines.png",
             [this](Frtk_Widget& w) { this->mainToolbar_callback(FR_TOOLS_JOIN_LINES); },
             FRTK_UP_BOX,
             "",
           },
           { "Loft",
             "Loft",
             { FRTK_TOOLBAR_BUTTON_HEGHT,FRTK_TOOLBAR_BUTTON_HEGHT },
             iconPath + "/32x32/" + "loft.png",
             [this](Frtk_Widget& w) { this->mainToolbar_callback(FR_TOOLS_LOFT); },
             FRTK_UP_BOX,
             "",
           },
           { "LoftBetweenFaces",
             "LoftBetweenFaces",
             { FRTK_TOOLBAR_BUTTON_HEGHT,FRTK_TOOLBAR_BUTTON_HEGHT },
             iconPath + "/32x32/" + "loft_between_faces.png",
             [this](Frtk_Widget& w) { this->mainToolbar_callback(FR_TOOLS_LOFT_BETWEEN_FACES); },
             FRTK_UP_BOX,
             "",
           },
           { "Pocket",
             "Pocket",
             { FRTK_TOOLBAR_BUTTON_HEGHT,FRTK_TOOLBAR_BUTTON_HEGHT },
             iconPath + "/32x32/" + "pocket.png",
             [this](Frtk_Widget& w) { this->mainToolbar_callback(FR_TOOLS_POCKET); },
             FRTK_UP_BOX,
             "",
           },
           { "SubtractFace",
             "SubtractFace",
             { FRTK_TOOLBAR_BUTTON_HEGHT,FRTK_TOOLBAR_BUTTON_HEGHT },
             iconPath + "/32x32/" + "subtract_face.png",
             [this](Frtk_Widget& w) { this->mainToolbar_callback(FR_TOOLS_SUBTRACT_FACE); },
             FRTK_UP_BOX,
             "",
           },
           { "Surface",
             "Surface",
             { FRTK_TOOLBAR_BUTTON_HEGHT,FRTK_TOOLBAR_BUTTON_HEGHT },
             iconPath + "/32x32/" + "surface.png",
             [this](Frtk_Widget& w) { this->mainToolbar_callback(FR_TOOLS_SURFACE); },
             FRTK_UP_BOX,
             "",
           },
           { "RemoveEdge",
             "RemoveEdge",
             { FRTK_TOOLBAR_BUTTON_HEGHT,FRTK_TOOLBAR_BUTTON_HEGHT },
             iconPath + "/32x32/" + "remove_edge.png",
             [this](Frtk_Widget& w) { this->mainToolbar_callback(FR_TOOLS_REMOVE_EDGE); },
             FRTK_UP_BOX,
             "",
           },
           { "SimplifiedFace",
             "SimplifiedFace",
             { FRTK_TOOLBAR_BUTTON_HEGHT,FRTK_TOOLBAR_BUTTON_HEGHT },
             iconPath + "/32x32/" + "simplified_face.png",
             [this](Frtk_Widget& w) { this->mainToolbar_callback(FR_TOOLS_SIMPLIFIED_FACE); },
             FRTK_UP_BOX,
             "",
           },
           { "SmartScale",
             "SmartScale",
             { FRTK_TOOLBAR_BUTTON_HEGHT,FRTK_TOOLBAR_BUTTON_HEGHT },
             iconPath + "/32x32/" + "smartscale.png",
             [this](Frtk_Widget& w) { this->mainToolbar_callback(FR_TOOLS_SMARTSCALE); },
             FRTK_UP_BOX,
             "",
           },
           { "SmartAlignment",
             "SmartAlignment",
             { FRTK_TOOLBAR_BUTTON_HEGHT,FRTK_TOOLBAR_BUTTON_HEGHT },
             iconPath + "/32x32/" + "smart_alignment.png",
             [this](Frtk_Widget& w) { this->mainToolbar_callback(FR_TOOLS_SMART_ALIGNMENT); },
             FRTK_UP_BOX,
             "",
           },
           { "SplitObject",
             "SplitObject",
             { FRTK_TOOLBAR_BUTTON_HEGHT,FRTK_TOOLBAR_BUTTON_HEGHT },
             iconPath + "/32x32/" + "split_object.png",
             [this](Frtk_Widget& w) { this->mainToolbar_callback(FR_TOOLS_SPLIT_OBJECT); },
             FRTK_UP_BOX,
             "",
           },
           { "Magnet",
             "Magnet",
             { FRTK_TOOLBAR_BUTTON_HEGHT,FRTK_TOOLBAR_BUTTON_HEGHT },
             iconPath + "/32x32/" + "magnet.png",
             [this](Frtk_Widget& w) { this->mainToolbar_callback(FR_TOOLS_MAGNET); },
             FRTK_UP_BOX,
             "",
           },
           { "Group",
             "Group",
             { FRTK_TOOLBAR_BUTTON_HEGHT,FRTK_TOOLBAR_BUTTON_HEGHT },
             iconPath + "/32x32/" + "group.png",
             [this](Frtk_Widget& w) { this->mainToolbar_callback(FR_TOOLS_GROUP); },
             FRTK_UP_BOX,
             "",
           },
           { "PolarPattern",
             "PolarPattern",
             { FRTK_TOOLBAR_BUTTON_HEGHT,FRTK_TOOLBAR_BUTTON_HEGHT },
             iconPath + "/32x32/" + "polar_pattern.png",
             [this](Frtk_Widget& w) { this->mainToolbar_callback(FR_TOOLS_POLAR_PATTERN); },
             FRTK_UP_BOX,
             "",
           },
           { "Merge",
             "Merge",
             { FRTK_TOOLBAR_BUTTON_HEGHT,FRTK_TOOLBAR_BUTTON_HEGHT },
             iconPath + "/32x32/" + "merge.png",
             [this](Frtk_Widget& w) { this->mainToolbar_callback(FR_TOOLS_MERGE); },
             FRTK_UP_BOX,
             "",
           },
           { "Fillet",
             "Fillet",
             { FRTK_TOOLBAR_BUTTON_HEGHT,FRTK_TOOLBAR_BUTTON_HEGHT },
             iconPath + "/32x32/" + "fillet.png",
             [this](Frtk_Widget& w) { this->mainToolbar_callback(FR_TOOLS_FILLET); },
             FRTK_UP_BOX,
             "",
           },
           { "Star",
             "Star",
             { FRTK_TOOLBAR_BUTTON_HEGHT,FRTK_TOOLBAR_BUTTON_HEGHT },
             iconPath + "/32x32/" + "star.png",
             [this](Frtk_Widget& w) { this->mainToolbar_callback(FR_TOOLS_STAR); },
             FRTK_UP_BOX,
             "",
           },
           { "GridSizePointFive",
             "GridSizePointFive",
             { FRTK_TOOLBAR_BUTTON_HEGHT,FRTK_TOOLBAR_BUTTON_HEGHT },
             iconPath + "/32x32/" + "GridSizePointFive.png",
             [this](Frtk_Widget& w) { this->mainToolbar_callback(FR_TOOLS_GRIDSIZE_POINT_FIVE); },
             FRTK_UP_BOX,
             "",
           },
           { "GridSizePointOne",
             "GridSizePointOne",
             { FRTK_TOOLBAR_BUTTON_HEGHT,FRTK_TOOLBAR_BUTTON_HEGHT },
             iconPath + "/32x32/" + "GridSizePointOne.png",
             [this](Frtk_Widget& w) { this->mainToolbar_callback(FR_TOOLS_GRIDSIZE_POINT_ONE); },
             FRTK_UP_BOX,
             "",
           },
           { "GridSizeOne",
             "GridSizeOne",
             { FRTK_TOOLBAR_BUTTON_HEGHT,FRTK_TOOLBAR_BUTTON_HEGHT },
             iconPath + "/32x32/" + "GridSizeOne.png",
             [this](Frtk_Widget& w) { this->mainToolbar_callback(FR_TOOLS_GRIDSIZE_ONE); },
             FRTK_UP_BOX,
             "",
           },
           { "GridSizeTwo",
             "GridSizeTwo",
             { FRTK_TOOLBAR_BUTTON_HEGHT,FRTK_TOOLBAR_BUTTON_HEGHT },
             iconPath + "/32x32/" + "GridSizeTwo.png",
             [this](Frtk_Widget& w) { this->mainToolbar_callback(FR_TOOLS_GRIDSIZE_TWO); },
             FRTK_UP_BOX,
             "",
           },
           { "GridSizeThree",
             "GridSizeThree",
             { FRTK_TOOLBAR_BUTTON_HEGHT,FRTK_TOOLBAR_BUTTON_HEGHT },
             iconPath + "/32x32/" + "GridSizeThree.png",
             [this](Frtk_Widget& w) { this->mainToolbar_callback(FR_TOOLS_GRIDSIZE_THREE); },
             FRTK_UP_BOX,
             "",
           },
           { "GridSizeFour",
             "GridSizeFour",
             { FRTK_TOOLBAR_BUTTON_HEGHT,FRTK_TOOLBAR_BUTTON_HEGHT },
             iconPath + "/32x32/" + "GridSizeFour.png",
             [this](Frtk_Widget& w) { this->mainToolbar_callback(FR_TOOLS_GRIDSIZE_FOUR); },
             FRTK_UP_BOX,
             "",
           },
           { "GridSizeFive",
             "GridSizeFive",
             { FRTK_TOOLBAR_BUTTON_HEGHT,FRTK_TOOLBAR_BUTTON_HEGHT },
             iconPath + "/32x32/" + "GridSizeFive.png",
             [this](Frtk_Widget& w) { this->mainToolbar_callback(FR_TOOLS_GRIDSIZE_FIVE); },
             FRTK_UP_BOX,
             "",
           },
           { "GridSizeSix",
             "GridSizeSix",
             { FRTK_TOOLBAR_BUTTON_HEGHT,FRTK_TOOLBAR_BUTTON_HEGHT },
             iconPath + "/32x32/" + "GridSizeSix.png",
             [this](Frtk_Widget& w) { this->mainToolbar_callback(FR_TOOLS_GRIDSIZE_SIX); },
             FRTK_UP_BOX,
             "",
           },
           { "GridSizeSeven",
             "GridSizeSeven",
             { FRTK_TOOLBAR_BUTTON_HEGHT,FRTK_TOOLBAR_BUTTON_HEGHT },
             iconPath + "/32x32/" + "GridSizeSeven.png",
             [this](Frtk_Widget& w) { this->mainToolbar_callback(FR_TOOLS_GRIDSIZE_SEVEN); },
             FRTK_UP_BOX,
             "",
           },
           { "GridSizeEight",
             "GridSizeEight",
             { FRTK_TOOLBAR_BUTTON_HEGHT,FRTK_TOOLBAR_BUTTON_HEGHT },
             iconPath + "/32x32/" + "GridSizeEight.png",
             [this](Frtk_Widget& w) { this->mainToolbar_callback(FR_TOOLS_GRIDSIZE_EIGHT); },
             FRTK_UP_BOX,
             "",
           },
           { "GridSizeNine",
             "GridSizeNine",
             { FRTK_TOOLBAR_BUTTON_HEGHT,FRTK_TOOLBAR_BUTTON_HEGHT },
             iconPath + "/32x32/" + "GridSizeNine.png",
             [this](Frtk_Widget& w) { this->mainToolbar_callback(FR_TOOLS_GRIDSIZE_NINE); },
             FRTK_UP_BOX,
             "",
           },
           { "GridSizeTen",
             "GridSizeTen",
             { FRTK_TOOLBAR_BUTTON_HEGHT,FRTK_TOOLBAR_BUTTON_HEGHT },
             iconPath + "/32x32/" + "GridSizeTen.png",
             [this](Frtk_Widget& w) { this->mainToolbar_callback(FR_TOOLS_GRIDSIZE_TEN); },
             FRTK_UP_BOX,
             "",
           },
           { "GridSizeTwenty",
             "GridSizeTwenty",
             { FRTK_TOOLBAR_BUTTON_HEGHT,FRTK_TOOLBAR_BUTTON_HEGHT },
             iconPath + "/32x32/" + "GridSizeTwenty.png",
             [this](Frtk_Widget& w) { this->mainToolbar_callback(FR_TOOLS_GRIDSIZE_TWENTY); },
             FRTK_UP_BOX,
             "",
           },
           { "GridSizeThirty",
             "GridSizeThirty",
             { FRTK_TOOLBAR_BUTTON_HEGHT,FRTK_TOOLBAR_BUTTON_HEGHT },
             iconPath + "/32x32/" + "GridSizeThirty.png",
             [this](Frtk_Widget& w) { this->mainToolbar_callback(FR_TOOLS_GRIDSIZE_THIRTY); },
             FRTK_UP_BOX,
             "",
           },
           { "GridSizeForty",
             "GridSizeForty",
             { FRTK_TOOLBAR_BUTTON_HEGHT,FRTK_TOOLBAR_BUTTON_HEGHT },
             iconPath + "/32x32/" + "GridSizeForty.png",
             [this](Frtk_Widget& w) { this->mainToolbar_callback(FR_TOOLS_GRIDSIZE_FORTY); },
             FRTK_UP_BOX,
             "",
           },
           { "GridSizeFifty",
             "GridSizeFifty",
             { FRTK_TOOLBAR_BUTTON_HEGHT,FRTK_TOOLBAR_BUTTON_HEGHT },
             iconPath + "/32x32/" + "GridSizeFifty.png",
             [this](Frtk_Widget& w) { this->mainToolbar_callback(FR_TOOLS_GRIDSIZE_FIFTY); },
             FRTK_UP_BOX,
             "",
           },
           { "GridSizeSixty",
             "GridSizeSixty",
             { FRTK_TOOLBAR_BUTTON_HEGHT,FRTK_TOOLBAR_BUTTON_HEGHT },
             iconPath + "/32x32/" + "GridSizeSixty.png",
             [this](Frtk_Widget& w) { this->mainToolbar_callback(FR_TOOLS_GRIDSIZE_SIXTY); },
             FRTK_UP_BOX,
             "",
           },
           { "GridSizeSeventy",
             "GridSizeSeventy",
             { FRTK_TOOLBAR_BUTTON_HEGHT,FRTK_TOOLBAR_BUTTON_HEGHT },
             iconPath + "/32x32/" + "GridSizeSeventy.png",
             [this](Frtk_Widget& w) { this->mainToolbar_callback(FR_TOOLS_GRIDSIZE_SEVENTY); },
             FRTK_UP_BOX,
             "",
           },
           { "GridSizeEighty",
             "GridSizeEighty",
             { FRTK_TOOLBAR_BUTTON_HEGHT,FRTK_TOOLBAR_BUTTON_HEGHT },
             iconPath + "/32x32/" + "GridSizeEighty.png",
             [this](Frtk_Widget& w) { this->mainToolbar_callback(FR_TOOLS_GRIDSIZE_EIGHTY); },
             FRTK_UP_BOX,
             "",
           },
           { "GridSizeNinety",
             "GridSizeNinety",
             { FRTK_TOOLBAR_BUTTON_HEGHT,FRTK_TOOLBAR_BUTTON_HEGHT },
             iconPath + "/32x32/" + "GridSizeNinety.png",
             [this](Frtk_Widget& w) { this->mainToolbar_callback(FR_TOOLS_GRIDSIZE_NINETY); },
             FRTK_UP_BOX,
             "",
           },
           { "GridSizeOneHundred",
             "GridSizeOneHundred",
             { FRTK_TOOLBAR_BUTTON_HEGHT,FRTK_TOOLBAR_BUTTON_HEGHT },
             iconPath + "/32x32/" + "GridSizeOneHundred.png",
             [this](Frtk_Widget& w) { this->mainToolbar_callback(FR_TOOLS_GRIDSIZE_ONE_HUNDRED); },
             FRTK_UP_BOX,
             "",
           },
        };
        //TODO : CHECK THE DIM
        std::shared_ptr<Frtk_MultiToolBarVwin>tb3 = std::make_shared<Frtk_MultiToolBarVwin>(0.0f, 22.0f, w(), FRTK_TOOLBAR_HEIGHT * 3 + 2, "", tools1, true);
        tb3->widgetType(FRTK_TOOLBARWIN);
        return tb3;
    }
}