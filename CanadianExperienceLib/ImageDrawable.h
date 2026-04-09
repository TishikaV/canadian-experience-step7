/**
 * @file ImageDrawable.h
 * @author Tishika Vashisth
 */

#ifndef CANADIANEXPERIENCE_IMAGEDRAWABLE_H
#define CANADIANEXPERIENCE_IMAGEDRAWABLE_H

#include <memory>

#include "Drawable.h"

/**
 * Drawable that renders an image.
 */
class ImageDrawable : public Drawable
{
private:
    /// The image we are drawing
    std::unique_ptr<wxImage> mImage;

    /// The graphics bitmap we will use
    wxGraphicsBitmap mBitmap;

    /// The image center
    wxPoint mCenter = wxPoint(0, 0);

public:
    ImageDrawable(const std::wstring& name, const std::wstring& filename);

    void Draw(const std::shared_ptr<wxGraphicsContext>& graphics) override;
    bool HitTest(wxPoint pos) override;

    /**
     * Get the image center
     * @return Center point
     */
    wxPoint GetCenter() const { return mCenter; }

    /**
     * Set the image center
     * @param center New center point
     */
    void SetCenter(wxPoint center) { mCenter = center; }
};

#endif //CANADIANEXPERIENCE_IMAGEDRAWABLE_H
