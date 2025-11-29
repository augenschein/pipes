#include "model.hpp"

#include "geometry/start.hpp"
#include "geometry/straight.hpp"
#include "geometry/elbow.hpp"
#include "geometry/joint.hpp"
#include "geometry/end.hpp"

// using this templated function allows embedding the geometry data in static
// arrays just large enough for the respective data while providing a single
// type accessing them through pointers

template <class Object>
constexpr
Model
create()
{
    return Model
    {
        Object::vertices_size,
        Object::vertices,
        Object::normals_size,
        Object::normals,
        Object::indices_size,
        Object::indices
    };
}

Model models[] =
{
    {},
    create<start_obj>(),
    create<straight_obj>(),
    create<elbow_obj>(),
    create<joint_obj>(),
    create<end_obj>()
};
