/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "car_collision.h"

using namespace CarCollision;

extern "C" float func_0057D2B8(float) throw();
extern "C" float func_0057D1F0(float);

extern "C" int func_0045ECB0(Body *self, int index)
{
    if (!self->active) return 0;
    Body *other = &self->bodies[index];
    if (!other->active) return 0;
    if (__builtin_fabsf(self->height - other->height) > 4.0f) return 0;
    float dx = other->boundsMax.x - self->boundsMin.x, dy = other->boundsMax.y - self->boundsMin.y;
    if (dx < 0.0f) return 0;
    if (dy < 0.0f) return 0;
    if (other->boundsSize.x + self->boundsSize.x < dx) return 0;
    if (other->boundsSize.y + self->boundsSize.y < dy) return 0;

    // Reject pairs whose closest approach exceeds the sum of their radii.
    Vec2 separation, motion, closest, predicted, localStart, localEnd;
    Vec2 hit, startPoint, endPoint, toA, toB, travel;
    motion.x = other->delta.x - self->delta.x;
    motion.y = other->delta.y - self->delta.y;
    separation.x = other->position.x - self->position.x;
    separation.y = other->position.y - self->position.y;
    float len = motion.x * motion.x + motion.y * motion.y;
    float proj = -separation.x * motion.x - separation.y * motion.y;
    if (proj <= 0.0f) {
        closest = separation;
    } else if (len <= proj) {
        closest.x = separation.x + motion.x;
        closest.y = separation.y + motion.y;
    } else {
        float t = proj / len;
        closest.x = separation.x + motion.x * t;
        closest.y = separation.y + motion.y * t;
    }
    if (self->combinedRadiusSq[index] < closest.x * closest.x + closest.y * closest.y) return 0;

    // Sweep each partner vertex against our edges in our local frame.
    predicted.x = other->predictedPosition.x - self->predictedPosition.x;
    predicted.y = other->predictedPosition.y - self->predictedPosition.y;
    float angle = other->angle - self->angle;
    float predictedAngle = other->predictedAngle - self->predictedAngle;
    float s0 = func_0057D2B8(-self->angle);
    float c0 = func_0057D1F0(-self->angle);
    float s1 = func_0057D2B8(-self->predictedAngle);
    float c1 = func_0057D1F0(-self->predictedAngle);
    localStart.x = c0 * separation.x - s0 * separation.y;
    localEnd.x = c1 * predicted.x - s1 * predicted.y;
    localStart.y = s0 * separation.x + c0 * separation.y;
    localEnd.y = s1 * predicted.x + c1 * predicted.y;
    float sa = func_0057D2B8(angle), ca = func_0057D1F0(angle);
    float sb = func_0057D2B8(predictedAngle), cb = func_0057D1F0(predictedAngle);
    float best = 2.0f;
    int vertex = -1;
    int edge = -1;
    int i, j;
    i = 0;
    do {
        if (other->vertices[i].flags != 0) continue;
        Edge *otherEdge = &other->edges[i];
        startPoint.x = ca * otherEdge->a.x - sa * otherEdge->a.y + localStart.x;
        startPoint.y = sa * otherEdge->a.x + ca * otherEdge->a.y + localStart.y;
        endPoint.x = cb * otherEdge->a.x - sb * otherEdge->a.y + localEnd.x;
        endPoint.y = sb * otherEdge->a.x + cb * otherEdge->a.y + localEnd.y;
        for (j = 0; j < 8; j++) {
            float start = startPoint.x * self->edges[j].normal.x + startPoint.y * self->edges[j].normal.y + self->edges[j].offset;
            float end = endPoint.x * self->edges[j].normal.x + endPoint.y * self->edges[j].normal.y + self->edges[j].offset;
            if (end > 0.0f || start < 0.0f) continue;
            toA.x = self->edges[j].a.x - startPoint.x;
            toA.y = self->edges[j].a.y - startPoint.y;
            toB.x = self->edges[j].b.x - startPoint.x;
            toB.y = self->edges[j].b.y - startPoint.y;
            travel.x = endPoint.x - startPoint.x;
            travel.y = endPoint.y - startPoint.y;
            float cross1 = toA.x * travel.y - toA.y * travel.x;
            float cross2 = toB.x * travel.y - toB.y * travel.x;
            if (cross1 < 0.0f && cross2 < 0.0f) continue;
            if (cross1 > 0.0f && cross2 > 0.0f) continue;
            float den = start - end;
            float t = den != 0.0f ? start / den : 1.0f;
            float time = (self->endTime - self->startTime) * t + self->startTime;
            bool outside = time < 0.0f || time > 1.0f;
            if (outside) continue;
            if (time < best) {
                best = time;
                vertex = i;
                edge = j;
                hit.x = startPoint.x + travel.x * t;
                hit.y = startPoint.y + travel.y * t;
            }
        }
    } while (++i < 8);
    if (vertex < 0) return 0;
    if ((self->carHit || self->vertexHit) && self->hitTime < best) return 0;
    self->edgeIndex = edge;
    self->hitTime = best;
    self->otherIndex = index;
    self->otherVertexIndex = vertex;
    self->carHit = 1;
    self->localContact = hit;
    self->carContact = 1;
    if (self->edgeIndex < 3) self->frontContact = 1;
    else if ((unsigned)(self->edgeIndex - 4) < 3) self->rearContact = 1;
    other->carContact = 1;
    if (self->otherVertexIndex < 4) other->frontContact = 1;
    else other->rearContact = 1;
    return 1;
}
