import QtQuick;
import QComponents;

Grid{
      id: root_grid;
      columns: 4;
      rows: 2;
      smooth: false; antialiasing: false;
      spacing: 4;
      property int childWidth:Math.floor(root_grid.height / root_grid.columns);
      property int childHeight: Math.floor( (root_grid.height / root_grid.rows) - root_grid.spacing );

      property real globalMin: -1.0;
      property real globalMax_RGB_ETC: 1.0;
      property real globalMax_SATURATION: 10;
      readonly property real m_ZERO: 0.0;

      LabelledSpinBox{
            id: m_brightness_control;
            label.text: "BRIGHTNESS";
            width: root_grid.childWidth; height: root_grid.childHeight;
            spinbox.min: root_grid.globalMin;
            spinbox.max: root_grid.globalMax_RGB_ETC;
      } property alias brightness_control : m_brightness_control;
      LabelledSpinBox{
            id: m_saturation_control;
            label.text: "SATURATION";
            width: root_grid.childWidth; height: root_grid.childHeight;
            spinbox.min: root_grid.globalMin;
            spinbox.max: root_grid.globalMax_SATURATION;
      } property alias saturation_control : m_saturation_control;
      LabelledSpinBox{
            id:m_contrast_control;
            label.text: "CONTRAST";
            width: root_grid.childWidth; height: root_grid.childHeight;
            spinbox.min: root_grid.globalMin;
            spinbox.max: root_grid.globalMax_RGB_ETC;
      } property alias contrast_control : m_contrast_control;
      LabelledSpinBox{
            id: m_colorization_control;
            label.text: "TINT \nSTRENGTH";
            width: root_grid.childWidth; height: root_grid.childHeight;
            spinbox.min: root_grid.m_ZERO;
            spinbox.max: root_grid.globalMax_RGB_ETC;
      } property alias colorization_control : m_colorization_control;
      LabelledSpinBox{
            id: m_colorization_R_control;
            label.text: "R_TINT";
            width: root_grid.childWidth; height: root_grid.childHeight;
            spinbox.min: root_grid.m_ZERO;
            spinbox.max: root_grid.globalMax_RGB_ETC;
      }property alias colorization_R_control : m_colorization_R_control;
      LabelledSpinBox{
            id: m_colorization_G_control;
            label.text:"G_TINT";
            width: root_grid.childWidth; height: root_grid.childHeight;
            spinbox.min: root_grid.m_ZERO;
            spinbox.max: root_grid.globalMax_RGB_ETC;
      }property alias colorization_G_control : m_colorization_G_control;
      LabelledSpinBox{
            id: m_colorization_B_control;
            label.text:"B_TINT";
            width: root_grid.childWidth; height: root_grid.childHeight;
            spinbox.min: root_grid.m_ZERO;
            spinbox.max: root_grid.globalMax_RGB_ETC;
      } property alias colorization_B_control : m_colorization_B_control;
      Column{
            id: m_column;
            width: root_grid.childWidth; height: root_grid.childHeight;
            LabelledSpinBox{
                  id: m_quantization_R;
                  label.text: "DEPTH_R";
                  height: Math.floor(root_grid.childHeight/3);
                  spinbox{
                  min: 1;
                  max: 8;
                  stepping: 1;
                  decimalPlaces: 0;
                  defaultValue: 8;
                  }
                  anchors.left: m_column.left;
                  anchors.right: m_column.right;
            }
            LabelledSpinBox{
                  id: m_quantization_G;
                  label.text: "DEPTH_G";
                  height: Math.floor(root_grid.childHeight/3);
                  spinbox{
                  min: 1;
                  max: 8;
                  stepping: 1;
                  decimalPlaces: 0;
                  defaultValue: 8;
                  }
                  anchors.left: m_column.left;
                  anchors.right: m_column.right;
            }
            LabelledSpinBox{
                  id: m_quantization_B;
                  label.text: "DEPTH_B";
                  height: Math.floor(root_grid.childHeight/3);
                  spinbox{
                  min: 1;
                  max: 8;
                  stepping: 1;
                  decimalPlaces: 0;
                  defaultValue: 8;
                  }
                  anchors.left: m_column.left;
                  anchors.right: m_column.right;
            }
      }

      property alias quantization_R : m_quantization_R;
      property alias quantization_G : m_quantization_G;
      property alias quantization_B : m_quantization_B;

}