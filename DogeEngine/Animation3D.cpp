#include <algorithm>
#include "Animation3D.h"

DOGE_NAMESPACE_BEGIN

float Animation3D::GetDuration()
{
	return duration;
}

float Animation3D::GetTotalTicksNum()
{
	return duration;
}

float Animation3D::GetTicksPerSecond()
{
	return ticksPerSecond;
}

int Animation3D::GetBoneAnimationNum()
{
    return nodes.size();
}

Animation3D::Node* Animation3D::GetBoneAnimation(int idx)
{
    if (idx >= nodes.size()) return nullptr;
    return nodes[idx];
}

std::string Animation3D::GetName()
{
	return name;
}

std::pair<unsigned int, unsigned int> Animation3D::Node::GetAppropriateKeyIndex(float timePoint)
{
    if (keyFrames.empty()) return std::make_pair(0, 0);

    unsigned int lastIdx = keyFrames.size() - 1;
    if (timePoint <= keyFrames[0].time)
    {
        return std::make_pair(0, 0);
    }
    else if (timePoint >= keyFrames[lastIdx].time)
    {
        return std::make_pair(lastIdx, lastIdx);
    }

    auto rightIter = std::lower_bound(keyFrames.begin(), keyFrames.end(), timePoint, [](const KeyFrame& key, float t) { return key.time < t; });

    auto leftIter = std::prev(rightIter);

    return { leftIter - keyFrames.begin(), rightIter - keyFrames.begin() };
}

DOGE_NAMESPACE_END