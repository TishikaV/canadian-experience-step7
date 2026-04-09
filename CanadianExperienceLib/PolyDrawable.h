/**
 * @file PolyDrawable.h
 * @author Tishika Vashisth
 *
 * A drawable based on polygon images.
 *
 * This class has a list of points and draws a polygon
 * drawable based on those points.
 */

#ifndef CANADIANEXPERIENCE_POLYDRAWABLE_H
#define CANADIANEXPERIENCE_POLYDRAWABLE_H

#include <vector>

#include "Drawable.h"

/**
 * A drawable based on polygon images.
 */
class PolyDrawable : public Drawable
{
private:
    /// The polygon color
    wxColour mColor = *wxBLACK;

    /// The array of point objects
    std::vector<wxPoint> mPoints;

    /// The transformed graphics path used to draw this polygon
    wxGraphicsPath mPath;

public:
    /// Destructor
    virtual ~PolyDrawable() {}

    /// Default constructor (disabled)
    PolyDrawable() = delete;

    /// Copy constructor (disabled)
    PolyDrawable(const PolyDrawable&) = delete;

    /// Assignment operator
    void operator=(const PolyDrawable&) = delete;

    PolyDrawable(const std::wstring& name);

    void Draw(const std::shared_ptr<wxGraphicsContext>& graphics) override;
    bool HitTest(wxPoint pos) override;
    void AddPoint(wxPoint point);

    /**
     * Set the polygon color
     * @param color New polygon color
     */
    void SetColor(wxColour color) { mColor = color; }

    /**
     * Get the polygon color
     * @return Polygon color
     */
    wxColour GetColor() const { return mColor; }
};

#endif //CANADIANEXPERIENCE_POLYDRAWABLE_H
