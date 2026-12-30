/*-------------------------------------------------------------------------
RgbwwColor provides a color object that can be directly consumed by NeoPixelBus

Written by Michael C. Miller.

I invest time and resources providing this open source code,
please support me by dontating (see https://github.com/Makuna/NeoPixelBus)

-------------------------------------------------------------------------
This file is part of the Makuna/NeoPixelBus library.

NeoPixelBus is free software: you can redistribute it and/or modify
it under the terms of the GNU Lesser General Public License as
published by the Free Software Foundation, either version 3 of
the License, or (at your option) any later version.

NeoPixelBus is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU Lesser General Public License for more details.

You should have received a copy of the GNU Lesser General Public
License along with NeoPixel.  If not, see
<http://www.gnu.org/licenses/>.
-------------------------------------------------------------------------*/
#pragma once


#define ENABLE_RGBCCT_RGBWW_MIGRATE

#ifdef ENABLE_RGBCCT_RGBWW_MIGRATE
#include "HsbColor.h"
#include "RgbColor.h"
#endif

struct RgbColor;
struct HslColor;
struct HsbColor;



// ------------------------------------------------------------------------
// RgbwwColor represents a color object that is represented by Red, Green, Blue
// component values and two extra White components.  
// While the white components are labeled as WW (warm) and CW (cool), they can be
// considered as the "warmer" and "cooler" whites of your LEDs; so that if yours
// have Nuetral and Cool, you could consider the WW as your nuetral. 
// It contains helpful color routines to manipulate the color.
// ------------------------------------------------------------------------
struct RgbwwColor : RgbColorBase
{
    typedef NeoRgbwwCurrentSettings SettingsObject;

    // ------------------------------------------------------------------------
    // Construct a RgbwwColor using R, G, B, WW, CW values (0-255)
    // ------------------------------------------------------------------------
    RgbwwColor(uint8_t r, uint8_t g, uint8_t b, uint8_t warmW = 0, uint8_t coolW = 0) :
        R(r), G(g), B(b), WW(warmW), CW(coolW)
    {
    };

    // ------------------------------------------------------------------------
    // Construct a RgbwwColor using a single brightness value (0-255)
    // This works well for creating gray tone colors
    // (0) = black, (255) = white, (128) = gray
    // ------------------------------------------------------------------------
    RgbwwColor(uint8_t brightness) :
        R(0), G(0), B(0), WW(brightness), CW(brightness)
    {
    };

    // ------------------------------------------------------------------------
    // Construct a RgbwwColor using RgbColor
    // ------------------------------------------------------------------------
    RgbwwColor(const RgbColor& color) :
        R(color.R),
        G(color.G),
        B(color.B),
        WW(0),
        CW(0)
    {
    };

    // ------------------------------------------------------------------------
    // Construct a RgbwwColor using RgbwColor
    // ------------------------------------------------------------------------
    RgbwwColor(const RgbwColor& color) :
        R(color.R),
        G(color.G),
        B(color.B),
        WW(color.W),
        CW(color.W)
    {
    };

    // ------------------------------------------------------------------------
    // Construct a RgbwwColor using HtmlColor
    // ------------------------------------------------------------------------
    RgbwwColor(const HtmlColor& color);

    // ------------------------------------------------------------------------
    // Construct a RgbwwColor using HslColor
    // ------------------------------------------------------------------------
    RgbwwColor(const HslColor& color);

    // ------------------------------------------------------------------------
    // Construct a RgbwwColor using HsbColor
    // ------------------------------------------------------------------------
    RgbwwColor(const HsbColor& color);

    // ------------------------------------------------------------------------
    // Construct a RgbwColor using RgbcctColor
    // ------------------------------------------------------------------------
    RgbwwColor(const RgbcctColor& color);

    // ------------------------------------------------------------------------
    // Construct a RgbwwColor that will have its values set in latter operations
    // CAUTION:  The R,G,B, WW, CW members are not initialized and may not be consistent
    // ------------------------------------------------------------------------
    RgbwwColor()
    {
    };

    // ------------------------------------------------------------------------
    // Comparison operators
    // ------------------------------------------------------------------------
    bool operator==(const RgbwwColor& other) const
    {
        return (R == other.R && G == other.G && B == other.B && WW == other.WW && CW == other.CW);
    };

    bool operator!=(const RgbwwColor& other) const
    {
        return !(*this == other);
    };

    // ------------------------------------------------------------------------
    // CompareTo method
    // compares against another color with the given epsilon (delta allowed)
    // returns the greatest difference of a set of elements, 
    //   0 = equal within epsilon delta
    //   negative - this is less than other
    //   positive - this is greater than other
    // ------------------------------------------------------------------------
    int16_t CompareTo(const RgbwwColor& other, uint8_t epsilon = 1)
    {
        return _Compare<RgbwwColor, int16_t>(*this, other, epsilon);
    }

    // ------------------------------------------------------------------------
    // Compare method
    // compares two colors with the given epsilon (delta allowed)
    // returns the greatest difference of a set of elements, 
    //   0 = equal within epsilon delta
    //   negative - left is less than right
    //   positive - left is greater than right
    // ------------------------------------------------------------------------
    static int16_t Compare(const RgbwwColor& left, const RgbwwColor& right, uint8_t epsilon = 1)
    {
        return _Compare<RgbwwColor, int16_t>(left, right, epsilon);
    }

    // ------------------------------------------------------------------------
    // operator [] - readonly
    // access elements in order by index rather than R,G,B,WW,CW
    // see static Count for the number of elements
    // ------------------------------------------------------------------------
    uint8_t operator[](size_t idx) const
    {
        switch (idx)
        {
        case 0:
            return R;
        case 1:
            return G;
        case 2:
            return B;
        case 3:
            return WW;
        default:
            return CW;
        }
    }

    // ------------------------------------------------------------------------
    // operator [] - read write
    // access elements in order by index rather than R,G,B,WW,CW
    // see static Count for the number of elements
    // ------------------------------------------------------------------------
    uint8_t& operator[](size_t idx)
    {
        switch (idx)
        {
        case 0:
            return R;
        case 1:
            return G;
        case 2:
            return B;
        case 3:
            return WW;
        default:
            return CW;
        }
    }

    // ------------------------------------------------------------------------
    // Returns if the color is grey, all values are equal other than whites
    // ------------------------------------------------------------------------
    bool IsMonotone() const
    {
        return (R == B && R == G);
    };

    // ------------------------------------------------------------------------
    // Returns if the color components are all zero, the white components maybe 
    // anything
    // ------------------------------------------------------------------------
    bool IsColorLess() const
    {
        return (R == 0 && B == 0 && G == 0);
    };

    // ------------------------------------------------------------------------
    // CalculateBrightness will calculate the overall brightness
    // NOTE: This is a simple linear brightness
    // ------------------------------------------------------------------------
    uint8_t CalculateBrightness() const;

    // ------------------------------------------------------------------------
    // Dim will return a new color that is blended to black with the given ratio
    // ratio - (0-255) where 255 will return the original color and 0 will return black
    // 
    // NOTE: This is a simple linear blend
    // ------------------------------------------------------------------------
    RgbwwColor Dim(uint8_t ratio) const;

    // ------------------------------------------------------------------------
    // Brighten will return a new color that is blended to white with the given ratio
    // ratio - (0-255) where 255 will return the original color and 0 will return white
    // 
    // NOTE: This is a simple linear blend
    // ------------------------------------------------------------------------
    RgbwwColor Brighten(uint8_t ratio) const;

    // ------------------------------------------------------------------------
    // Darken will adjust the color by the given delta toward black
    // NOTE: This is a simple linear change
    // delta - (0-255) the amount to dim the color
    // ------------------------------------------------------------------------
    void Darken(uint8_t delta);

    // ------------------------------------------------------------------------
    // Lighten will adjust the color by the given delta toward white
    // NOTE: This is a simple linear change
    // delta - (0-255) the amount to lighten the color
    // ------------------------------------------------------------------------
    void Lighten(uint8_t delta);

    // ------------------------------------------------------------------------
    // LinearBlend between two colors by the amount defined by progress variable
    // left - the color to start the blend at
    // right - the color to end the blend at
    // progress - (0.0 - 1.0) value where 0 will return left and 1.0 will return right
    //     and a value between will blend the color weighted linearly between them
    // ------------------------------------------------------------------------
    static RgbwwColor LinearBlend(const RgbwwColor& left, const RgbwwColor& right, float progress);
    // progress - (0 - 255) value where 0 will return left and 255 will return right
    //     and a value between will blend the color weighted linearly between them
    // ------------------------------------------------------------------------
    static RgbwwColor LinearBlend(const RgbwwColor& left, const RgbwwColor& right, uint8_t progress);

    // ------------------------------------------------------------------------
    // BilinearBlend between four colors by the amount defined by 2d variable
    // c00 - upper left quadrant color
    // c01 - upper right quadrant color
    // c10 - lower left quadrant color
    // c11 - lower right quadrant color
    // x - unit value (0.0 - 1.0) that defines the blend progress in horizontal space
    // y - unit value (0.0 - 1.0) that defines the blend progress in vertical space
    // ------------------------------------------------------------------------
    static RgbwwColor BilinearBlend(const RgbwwColor& c00, 
        const RgbwwColor& c01, 
        const RgbwwColor& c10, 
        const RgbwwColor& c11, 
        float x, 
        float y);

    uint16_t CalcTotalTenthMilliAmpere(const SettingsObject& settings)
    {
        auto total = 0;

        total += R * settings.RedTenthMilliAmpere / Max;
        total += G * settings.GreenTenthMilliAmpere / Max;
        total += B * settings.BlueTenthMilliAmpere / Max;
        total += WW * settings.WarmWhiteTenthMilliAmpere / Max;
        total += CW * settings.CoolWhiteTenthMilliAmpere / Max;

        return total;
    }

    // ------------------------------------------------------------------------
    // Red, Green, Blue, Warm White, Cool White color members (0-255) where 
    // (0,0,0,0,0) is black and 
    // (255,255,255, 0, 0) is a white 
    // (0,0,0,255,0) is warm white and
    // (0,0,0,0,255) is cool white and
    // Note (255,255,255,255,255) is extreme bright white
    // ------------------------------------------------------------------------
    uint8_t R;
    uint8_t G;
    uint8_t B;
    uint8_t WW;
    uint8_t CW;

    const static uint8_t Max = 255;
    const static size_t Count = 5; // five elements in []

    
    #ifdef ENABLE_RGBCCT_RGBWW_MIGRATE


  /************************************************************************************************************************************
  ******* BrightnessRGB *****************************************************************************************************************************
  ************************************************************************************************************************************/
 
  uint8_t  _briRGB = 255;                      // 0..255

  void setBrightnessRGB(uint8_t bri_rgb) 
  {
    _briRGB = bri_rgb;
  }

  uint8_t getBrightnessRGB() 
  {
    return _briRGB;
  }

  uint8_t getBrightnessCCT() 
  {
    return _briCCT;
  }

  /************************************************************************************************************************************
  ******* BrightnessCCT *****************************************************************************************************************************
  ************************************************************************************************************************************/

  uint8_t  _briCCT = 255;                      // 0..255

  void setBrightnessCCT(uint8_t bri_cct) 
  {
    _briCCT = bri_cct;
  }

  uint8_t getBrightnessCCT255() {
    return _briCCT;
  }

  /************************************************************************************************************************************
  ******* Brightness *****************************************************************************************************************************
  ************************************************************************************************************************************/
 
//   void setBrightness(uint8_t bri) 
//   {
//     _briRGB = _briCCT = bri;
//   }

  uint8_t getMaxBrightness(void) 
  {
    return (_briRGB >= _briCCT) ? _briRGB : _briCCT;
  }


  uint32_t getU32() const
  {
    return (static_cast<uint32_t>(WW) << 24) | 
           (static_cast<uint32_t>(R) << 16) | 
           (static_cast<uint32_t>(G) << 8) | 
           static_cast<uint32_t>(B);
  }

// Set RGB values without modifying white channels
inline void setRGB(uint8_t r, uint8_t g, uint8_t b) {
    R = r;
    G = g;
    B = b;
}

// Comparison methods
// inline bool operator==(const RgbwwColor& other) const {
//     return (R == other.R && G == other.G && B == other.B && WW == other.WW && CW == other.CW);
// }

// inline bool operator!=(const RgbwwColor& other) const {
//     return !(*this == other);
// }

// Brightness adjustment
inline void setBrightness(uint8_t bri) {
    WW = CW = R = G = B = (bri * 255) >> 8;
}

inline uint8_t getBrightness() const {
    return std::max({R, G, B, WW, CW});
}

// // Blend functions
// static inline RgbwwColor LinearBlend(const RgbwwColor& left, const RgbwwColor& right, float progress) {
//     return RgbwwColor(
//         static_cast<uint8_t>(left.R + (right.R - left.R) * progress),
//         static_cast<uint8_t>(left.G + (right.G - left.G) * progress),
//         static_cast<uint8_t>(left.B + (right.B - left.B) * progress),
//         static_cast<uint8_t>(left.WW + (right.WW - left.WW) * progress),
//         static_cast<uint8_t>(left.CW + (right.CW - left.CW) * progress)
//     );
// }

// inline void setHue360(uint16_t hue) {
//     HsbColor hsb = HsbColor(RgbColor(R, G, B));
//     hsb.H = hue / 360.0f;
//     *this = RgbwwColor(hsb);
// }

// inline void setSat255(uint8_t sat) {
//     HsbColor hsb = HsbColor(RgbColor(R, G, B));
//     hsb.S = sat / 255.0f;
//     *this = RgbwwColor(hsb);
// }

// inline uint16_t getHue360() const {
//     return static_cast<uint16_t>(HsbColor(RgbColor(R, G, B)).H * 360.0f);
// }

// inline uint8_t getSat255() const {
//     return static_cast<uint8_t>(HsbColor(RgbColor(R, G, B)).S * 255.0f);
// }


inline void setHue360(uint16_t hue) {
    HsbColor hsb = HsbColor(RgbColor(R, G, B));
    hsb.H = hue / 360.0f;
    *this = RgbwwColor(hsb);
}

inline void setSat255(uint8_t sat) {
    HsbColor hsb = HsbColor(RgbColor(R, G, B));
    hsb.S = sat / 255.0f;
    *this = RgbwwColor(hsb);
}
inline uint16_t getHue360() const {
    return static_cast<uint16_t>(HsbColor(RgbColor(R, G, B)).H * 360.0f);
}

inline uint8_t getSat255() const {
    return static_cast<uint8_t>(HsbColor(RgbColor(R, G, B)).S * 255.0f);
}


inline RgbwwColor WithBrightness(uint8_t bri = 255) const {
    return RgbwwColor(
        (R * bri) >> 8,
        (G * bri) >> 8,
        (B * bri) >> 8,
        (WW * bri) >> 8,
        (CW * bri) >> 8
    );
}

// Debug print
inline void debug_print(const char* name = nullptr) const {
    if (name) {
        Serial.print(name);
        Serial.print("=");
    }
    Serial.printf("%d,%d,%d,%d,%d\n", R, G, B, WW, CW);
}


  /************************************************************************************************************************************
  ******* ColorTemperature *****************************************************************************************************************************
  ************************************************************************************************************************************/

  /**
   * @brief 
   * Removed unnecessary void in function signatures: Functions that do not take parameters do not need the void keyword.
   * Replaced pointer parameters with references in getCCTRange: Using references makes the code cleaner and avoids null checks.
   * Used bit shifts for mapping in setCCT and getCCT: This can be faster than the map function as it avoids function call overhead.
   * Simplified setCCT_Kelvin logic: Used direct arithmetic operations for scaling, which can be more efficient.
   * Made functions const where applicable: Indicating that these functions do not modify the state of the object.
   * 
   */

#ifndef CCT_MIN_DEFAULT
  #define CCT_MIN_DEFAULT 153          // 6500K
#endif
#ifndef CCT_MAX_DEFAULT
  #define CCT_MAX_DEFAULT 500          // 2000K
#endif
  uint16_t _cct = CCT_MIN_DEFAULT;             // 153..500, default to 153 (cold white)
  uint16_t _cct_min_range = CCT_MIN_DEFAULT;   // the minimum CT rendered range
  uint16_t _cct_max_range = CCT_MAX_DEFAULT;   // the maximum CT rendered range

  uint16_t get_CTRangeMin() const {
    return _cct_min_range;
  }

  uint16_t get_CTRangeMax() const {
    return _cct_max_range;
  }

  void setCCTRange(uint16_t cct_min_range, uint16_t cct_max_range) {
    _cct_min_range = cct_min_range;
    _cct_max_range = cct_max_range;
  }

  void getCCTRange(uint16_t &cct_min_range, uint16_t &cct_max_range) const {
    cct_min_range = _cct_min_range;
    cct_max_range = _cct_max_range;
  }

  void setCCT(uint8_t cct_255) {
    uint16_t cct = _cct_min_range + ((static_cast<uint32_t>(cct_255) * (_cct_max_range - _cct_min_range)) >> 8);
    setCCT_Kelvin(cct);
  }

  void setCCT_Kelvin(uint16_t cct) {
    cct = (cct < CCT_MIN_DEFAULT) ? CCT_MIN_DEFAULT : (cct > CCT_MAX_DEFAULT ? CCT_MAX_DEFAULT : cct);
    WW = ((cct - _cct_min_range) * 255) / (_cct_max_range - _cct_min_range);
    CW = 255 - WW;
    _cct = cct;
  }

  uint16_t getCCT_Kelvin() const {
    return _cct;
  }

  uint8_t getCCT() const {
    return ((static_cast<uint32_t>(_cct - _cct_min_range) * 255) / (_cct_max_range - _cct_min_range));
  }


#endif // ENABLE_RGBCCT_RGBWW_MIGRATE

  /************************************************************************************************************************************
  ******* Debug                  ******************************************************************************************************
  ************************************************************************************************************************************/

  void debug_print(const char* name = nullptr) 
  {
    if (name) {
      Serial.print(name);
      Serial.print('=');
    }
    Serial.printf("%d,%d,%d,%d,%d\n\r", R, G, B, CW, WW);
  }

private:
    inline static uint8_t _elementDim(uint8_t value, uint8_t ratio)
    {
        return (static_cast<uint16_t>(value) * (static_cast<uint16_t>(ratio) + 1)) >> 8;
    }

    inline static uint8_t _elementBrighten(uint8_t value, uint8_t ratio)
    {
        uint16_t element = ((static_cast<uint16_t>(value) + 1) << 8) / (static_cast<uint16_t>(ratio) + 1);

        if (element > Max)
        {
            element = Max;
        }
        else
        {
            element -= 1;
        }
        return element;
    }
};

