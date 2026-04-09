/**
 * @file PictureFactory.h
 * @author Tishika Vashisth
 */

#ifndef CANADIANEXPERIENCE_PICTUREFACTORY_H
#define CANADIANEXPERIENCE_PICTUREFACTORY_H

#include <memory>

class Picture;

/**
 * A factory class that builds our picture.
 */
class PictureFactory
{
public:
    std::shared_ptr<Picture> Create(std::wstring imagesDir);
};

#endif //CANADIANEXPERIENCE_PICTUREFACTORY_H
