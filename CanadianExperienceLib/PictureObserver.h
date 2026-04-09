/**
 * @file PictureObserver.h
 * @author Tishika Vashisth
 *
 * Observer base class for a picture.
 *
 * This class implements the base class functionality for
 * an observer in the observer pattern.
 */

#ifndef CANADIANEXPERIENCE_PICTUREOBSERVER_H
#define CANADIANEXPERIENCE_PICTUREOBSERVER_H

#include <memory>

class Picture;

/**
 * Observer base class for a picture.
 */
class PictureObserver
{
private:
    /// Picture we are observing
    std::shared_ptr<Picture> mPicture;

protected:
    /**
     * Constructor
     */
    PictureObserver() {}

public:
    /// Copy Constructor (Disabled)
    PictureObserver(const PictureObserver&) = delete;

    /// Assignment Operator (Disabled)
    void operator=(const PictureObserver&) = delete;

    virtual ~PictureObserver();

    /// This function is called to update any observers
    virtual void UpdateObserver() = 0;

    /**
     * Get the picture we are observing
     * @return Pointer to picture
     */
    std::shared_ptr<Picture> GetPicture() { return mPicture; }

    /**
     * Set the picture for this observer
     * @param picture The picture to set
     */
    void SetPicture(std::shared_ptr<Picture> picture);
};

#endif //CANADIANEXPERIENCE_PICTUREOBSERVER_H
