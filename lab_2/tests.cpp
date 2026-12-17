#include "Console.h"
#include "LifeParser.h"
#include <iostream>
#include <gtest/gtest.h>
#include <cstdio>
#include <cstdlib>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <unistd.h>

TEST(Rule, ClassicBirthAndSurvival) {
    const Rule rule("B3/S23");
    for (int neighbours = 0; neighbours <= 8; ++neighbours) {
        EXPECT_EQ(rule.isBorn(neighbours), neighbours == 3);
        EXPECT_EQ(rule.survives(neighbours), neighbours == 2 || neighbours == 3);
    }
}

TEST(Rule, RejectsInvalidRules) {
    EXPECT_THROW(Rule("B9/S23"), std::invalid_argument);
    EXPECT_THROW(Rule("B33/S23"), std::invalid_argument);
}

TEST(Field, CountsNeighboursAcrossBothEdges) {
    Field field(5, 4);
    field.setAlive(4, 0, true);
    field.setAlive(0, 3, true);
    field.setAlive(4, 3, true);
    EXPECT_EQ(field.countNeighbours(0, 0), 3);
}

TEST(Game, BlinkerAcrossEdges) {
    Field field(5, 5);
    field.setAlive(4, 0, true);
    field.setAlive(0, 0, true);
    field.setAlive(1, 0, true);
    Game game("Blinker", Rule(), field);

    game.step();

    EXPECT_TRUE(game.getField().isAlive(0, 4));
    EXPECT_TRUE(game.getField().isAlive(0, 0));
    EXPECT_TRUE(game.getField().isAlive(0, 1));
    EXPECT_FALSE(game.getField().isAlive(4, 0));
    EXPECT_FALSE(game.getField().isAlive(1, 0));

    game.step();

    EXPECT_EQ(game.getField().toString(), field.toString());
    EXPECT_EQ(game.getStep(), 2);
}

TEST(Game, SeedsBirthsAtTwoNeighbours) {
    Field pair(5, 5);
    pair.setAlive(2, 2, true);
    pair.setAlive(3, 2, true);
    Game game("Seeds", Rule("B2/S"), pair);
    game.step();
    EXPECT_TRUE(game.getField().isAlive(2, 1));
    EXPECT_FALSE(game.getField().isAlive(2, 2));
}

TEST(LifeParser, SavesAndLoadsUniverse) {
    Field field(4, 3);
    field.setAlive(3, 1, true);
    Game original("Example", Rule("B36/S23"), field);
    std::stringstream saved;
    saved << original;
    Game loaded("Empty", Rule(), Field(1, 1));
    saved >> loaded;
    EXPECT_EQ(loaded.getName(), "Example");
    EXPECT_EQ(loaded.getRule().toString(), "B36/S23");
    EXPECT_EQ(loaded.getField().width(), 4);
    EXPECT_EQ(loaded.getField().height(), 3);
    EXPECT_EQ(loaded.getField().toString(), field.toString());
}

TEST(Game, ZeroAndNegativeStepsPreserveState) {
    Field field(5, 5);
    field.setAlive(2, 2, true);
    Game game("Single", Rule(), field);
    game.step(0);
    EXPECT_THROW(game.step(-1), std::invalid_argument);
    EXPECT_EQ(game.getStep(), 0);
    EXPECT_EQ(game.getField().toString(), field.toString());
}

TEST(LifeParser, RejectsMalformedCoordinates) {
    std::istringstream input("#Life 1.06\n#N Example\n#R B3/S23\n#S 5 5\n2 x\n");
    Game game("Empty", Rule(), Field(1, 1));
    EXPECT_THROW(input >> game, std::runtime_error);
}

TEST(LifeParser, SavesCurrentGenerationToFile) {
    char path[] = "/tmp/lab2-life-XXXXXX";
    const int fd = mkstemp(path);
    ASSERT_NE(fd, -1);
    close(fd);

    Field field(5, 5);
    field.setAlive(1, 2, true);
    field.setAlive(2, 2, true);
    field.setAlive(3, 2, true);
    Game game("Blinker", Rule(), field);
    game.step();
    EXPECT_NO_THROW({
        LifeParser::save(path, game);
        const Game loaded = LifeParser::load(path);
        EXPECT_EQ(loaded.getName(), game.getName());
        EXPECT_EQ(loaded.getField().toString(), game.getField().toString());
        EXPECT_EQ(loaded.getStep(), 0);
    });
    EXPECT_EQ(std::remove(path), 0);
}

TEST(Rule, AcceptsZeroAndEightNeighbours) {
    const Rule rule("B08/S08");

    EXPECT_TRUE(rule.isBorn(0));
    EXPECT_TRUE(rule.isBorn(8));
    EXPECT_TRUE(rule.survives(0));
    EXPECT_TRUE(rule.survives(8));
    EXPECT_FALSE(rule.isBorn(-1));
    EXPECT_FALSE(rule.isBorn(9));
    EXPECT_FALSE(rule.survives(-1));
    EXPECT_FALSE(rule.survives(9));
}

TEST(Field, RejectsZeroAndNegativeSizes) {
    EXPECT_THROW(Field(0, 5), std::invalid_argument);
    EXPECT_THROW(Field(5, 0), std::invalid_argument);
    EXPECT_THROW(Field(-1, 5), std::invalid_argument);
    EXPECT_THROW(Field(5, -1), std::invalid_argument);
}

TEST(Game, HandlesOneCellField) {
    Field field(1, 1);
    field.setAlive(0, 0, true);
    Game game("One cell", Rule(), field);

    game.step();

    EXPECT_FALSE(game.getField().isAlive(0, 0));
    EXPECT_EQ(game.getStep(), 1);
}

TEST(Game, RejectsStepCounterOverflow) {
    const Field field(3, 3);
    Game game("Empty", Rule(), field);
    game.step();

    EXPECT_THROW(game.step(std::numeric_limits<int>::max()), std::overflow_error);
    EXPECT_EQ(game.getStep(), 1);
    EXPECT_EQ(game.getField().toString(), field.toString());
}

TEST(LifeParser, RejectsEmptyInput) {
    std::istringstream input("");
    Game game("Empty", Rule(), Field(1, 1));

    EXPECT_THROW(input >> game, std::runtime_error);
}

TEST(LifeParser, RejectsZeroFieldWidth) {
    std::istringstream input("#Life 1.06\n#S 0 5\n");
    Game game("Empty", Rule(), Field(1, 1));

    EXPECT_THROW(input >> game, std::runtime_error);
}

namespace {

class ConsoleLoadTest : public testing::Test {
protected:
    std::string path;
    std::ostringstream output;
    std::ostringstream errors;

    void SetUp() override {
        char filename[] = "/tmp/lab2-console-XXXXXX";
        const int fd = mkstemp(filename);
        ASSERT_NE(fd, -1);
        close(fd);
        path = filename;
    }

    void TearDown() override {
        if (!path.empty()) {
            std::remove(path.c_str());
        }
    }

    void runLoad(Game& game, const std::string& filename) {
        std::istringstream input("load " + filename + "\nexit\n");
        auto* oldInput = std::cin.rdbuf(input.rdbuf());
        auto* oldOutput = std::cout.rdbuf(output.rdbuf());
        auto* oldErrors = std::cerr.rdbuf(errors.rdbuf());

        EXPECT_NO_THROW(ConsoleUI(game).run());

        std::cin.rdbuf(oldInput);
        std::cout.rdbuf(oldOutput);
        std::cerr.rdbuf(oldErrors);
    }
};

TEST_F(ConsoleLoadTest, ReplacesAndDisplaysCurrentGame) {
    Field savedField(4, 3);
    savedField.setAlive(2, 1, true);
    LifeParser::save(path, Game("Saved", Rule("B36/S23"), savedField));

    Game game("Current", Rule(), Field(2, 2));
    game.step();
    runLoad(game, path);

    EXPECT_EQ(game.getName(), "Saved");
    EXPECT_EQ(game.getRule().toString(), "B36/S23");
    EXPECT_EQ(game.getField().width(), 4);
    EXPECT_EQ(game.getField().height(), 3);
    EXPECT_EQ(game.getField().toString(), savedField.toString());
    EXPECT_EQ(game.getStep(), 0);
    EXPECT_NE(output.str().find("Universe: Saved"), std::string::npos);
    EXPECT_NE(output.str().find("load <file>"), std::string::npos);
    EXPECT_TRUE(errors.str().empty());
}

TEST_F(ConsoleLoadTest, PreservesCurrentGameWhenFileCannotBeOpened) {
    Field field(4, 3);
    field.setAlive(1, 1, true);
    Game game("Current", Rule(), field);
    const std::string missingFile = path + "/missing.life";
    runLoad(game, missingFile);

    EXPECT_EQ(game.getName(), "Current");
    EXPECT_EQ(game.getField().toString(), field.toString());
    EXPECT_NE(errors.str().find("Cannot read: " + missingFile), std::string::npos);
}

}  // namespace
