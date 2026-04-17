#include <gtest/gtest.h>
#include "Facade.h"

TEST(Facade, PlayValidFile) {
    MediaPlayer player;
    EXPECT_TRUE(player.play("movie.mp4"));
}

TEST(Facade, PlayInvokesVideoDecoder) {
    MediaPlayer player;
    player.play("movie.mp4");
    EXPECT_EQ(player.videoDecoder().lastFile(), "movie.mp4");
}

TEST(Facade, PlayInvokesAudioDecoder) {
    MediaPlayer player;
    player.play("movie.mp4");
    EXPECT_EQ(player.audioDecoder().lastFile(), "movie.mp4");
}

TEST(Facade, PlayInvokesRenderer) {
    MediaPlayer player;
    player.play("movie.mp4");
    EXPECT_TRUE(player.renderer().wasRendered());
}

TEST(Facade, EmptyFileNameReturnsFalse) {
    MediaPlayer player;
    EXPECT_FALSE(player.play(""));
}
