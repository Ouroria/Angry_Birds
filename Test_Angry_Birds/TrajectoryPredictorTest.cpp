
#include "pch.h"
#include <gtest/gtest.h>
#include "TrajectoryPredictor.h"

TEST(TrajectoryPredictorTests, GeneratesTrajectoryPoints)
{
    TrajectoryPredictor predictor;

    ShotSettings settings;
    settings.setOrigin(0.0f, 10.0f, 0.0f);
    settings.setDirection(1.0f, 1.0f, 0.0f);
    settings.setSpeed(10.0f);

    predictor.PredictUntilContact(settings);

    EXPECT_FALSE(
        predictor.GetTrajectoryPoints().empty()
    );
}

TEST(TrajectoryPredictorTests, FirstPointIsOrigin)
{
    TrajectoryPredictor predictor;

    ShotSettings settings;
    settings.setOrigin(2.0f, 10.0f, 3.0f);
    settings.setDirection(1.0f, 1.0f, 0.0f);
    settings.setSpeed(10.0f);

    predictor.PredictUntilContact(settings);

    const auto& points =
        predictor.GetTrajectoryPoints();

    ASSERT_FALSE(points.empty());

    EXPECT_FLOAT_EQ(points.front().x, 2.0f);
    EXPECT_FLOAT_EQ(points.front().y, 10.0f);
    EXPECT_FLOAT_EQ(points.front().z, 3.0f);
}

TEST(TrajectoryPredictorTests, ClearRemovesAllPoints)
{
    TrajectoryPredictor predictor;

    ShotSettings settings;
    settings.setOrigin(0.0f, 10.0f, 0.0f);
    settings.setDirection(1.0f, 1.0f, 0.0f);
    settings.setSpeed(10.0f);

    predictor.PredictUntilContact(settings);
    predictor.Clear();

    EXPECT_TRUE(
        predictor.GetTrajectoryPoints().empty()
    );
}
