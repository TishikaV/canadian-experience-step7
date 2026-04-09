project(CanadianExperienceLib)

set(SOURCE_FILES
        pch.h
        Actor.cpp Actor.h
        AnimChannel.cpp AnimChannel.h
        AnimChannelAngle.cpp AnimChannelAngle.h
        AnimChannelPoint.cpp AnimChannelPoint.h
        Drawable.cpp Drawable.h
        FriendFactory.cpp FriendFactory.h
        HaroldFactory.cpp HaroldFactory.h
        HeadTop.cpp HeadTop.h
        ImageDrawable.cpp ImageDrawable.h
        MainFrame.cpp MainFrame.h
        PictureFactory.cpp PictureFactory.h
        ViewEdit.cpp ViewEdit.h
        ViewTimeline.cpp ViewTimeline.h
        Picture.cpp Picture.h
        PictureObserver.cpp PictureObserver.h
        PolyDrawable.cpp PolyDrawable.h
        Timeline.cpp Timeline.h
        TimelineDlg.cpp TimelineDlg.h
        )

find_package(wxWidgets COMPONENTS core base xrc html xml REQUIRED)
include(${wxWidgets_USE_FILE})

add_library(${PROJECT_NAME} STATIC ${SOURCE_FILES})

target_link_libraries(${PROJECT_NAME} ${wxWidgets_LIBRARIES})
target_precompile_headers(${PROJECT_NAME} PRIVATE pch.h)
