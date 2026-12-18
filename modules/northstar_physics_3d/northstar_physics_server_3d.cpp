/**************************************************************************/
/*  northstar_physics_server_3d.cpp                                           */
/**************************************************************************/
/*                         This file is part of:                          */
/*                             NORTHSTAR ENGINE                               */
/*                        https://northstarengine.org                         */
/**************************************************************************/
/* Copyright (c) 2014-present Northstar Engine contributors (see AUTHORS.md). */
/* Copyright (c) 2007-2014 Juan Linietsky, Ariel Manzur.                  */
/*                                                                        */
/* Permission is hereby granted, free of charge, to any person obtaining  */
/* a copy of this software and associated documentation files (the        */
/* "Software"), to deal in the Software without restriction, including    */
/* without limitation the rights to use, copy, modify, merge, publish,    */
/* distribute, sublicense, and/or sell copies of the Software, and to     */
/* permit persons to whom the Software is furnished to do so, subject to  */
/* the following conditions:                                              */
/*                                                                        */
/* The above copyright notice and this permission notice shall be         */
/* included in all copies or substantial portions of the Software.        */
/*                                                                        */
/* THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND,        */
/* EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF     */
/* MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. */
/* IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY   */
/* CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT,   */
/* TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE      */
/* SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.                 */
/**************************************************************************/

#include "northstar_physics_server_3d.h"

#include "northstar_body_direct_state_3d.h"
#include "northstar_broad_phase_3d_bvh.h"
#include "joints/northstar_cone_twist_joint_3d.h"
#include "joints/northstar_generic_6dof_joint_3d.h"
#include "joints/northstar_hinge_joint_3d.h"
#include "joints/northstar_pin_joint_3d.h"
#include "joints/northstar_slider_joint_3d.h"

#include "core/debugger/engine_debugger.h"
#include "core/os/os.h"

#define FLUSH_QUERY_CHECK(m_object) \
	ERR_FAIL_COND_MSG(m_object->get_space() && flushing_queries, "Can't change this state while flushing queries. Use call_deferred() or set_deferred() to change monitoring state instead.");

RID NorthstarPhysicsServer3D::world_boundary_shape_create() {
	NorthstarShape3D *shape = memnew(NorthstarWorldBoundaryShape3D);
	RID rid = shape_owner.make_rid(shape);
	shape->set_self(rid);
	return rid;
}
RID NorthstarPhysicsServer3D::separation_ray_shape_create() {
	NorthstarShape3D *shape = memnew(NorthstarSeparationRayShape3D);
	RID rid = shape_owner.make_rid(shape);
	shape->set_self(rid);
	return rid;
}
RID NorthstarPhysicsServer3D::sphere_shape_create() {
	NorthstarShape3D *shape = memnew(NorthstarSphereShape3D);
	RID rid = shape_owner.make_rid(shape);
	shape->set_self(rid);
	return rid;
}
RID NorthstarPhysicsServer3D::box_shape_create() {
	NorthstarShape3D *shape = memnew(NorthstarBoxShape3D);
	RID rid = shape_owner.make_rid(shape);
	shape->set_self(rid);
	return rid;
}
RID NorthstarPhysicsServer3D::capsule_shape_create() {
	NorthstarShape3D *shape = memnew(NorthstarCapsuleShape3D);
	RID rid = shape_owner.make_rid(shape);
	shape->set_self(rid);
	return rid;
}
RID NorthstarPhysicsServer3D::cylinder_shape_create() {
	NorthstarShape3D *shape = memnew(NorthstarCylinderShape3D);
	RID rid = shape_owner.make_rid(shape);
	shape->set_self(rid);
	return rid;
}
RID NorthstarPhysicsServer3D::convex_polygon_shape_create() {
	NorthstarShape3D *shape = memnew(NorthstarConvexPolygonShape3D);
	RID rid = shape_owner.make_rid(shape);
	shape->set_self(rid);
	return rid;
}
RID NorthstarPhysicsServer3D::concave_polygon_shape_create() {
	NorthstarShape3D *shape = memnew(NorthstarConcavePolygonShape3D);
	RID rid = shape_owner.make_rid(shape);
	shape->set_self(rid);
	return rid;
}
RID NorthstarPhysicsServer3D::heightmap_shape_create() {
	NorthstarShape3D *shape = memnew(NorthstarHeightMapShape3D);
	RID rid = shape_owner.make_rid(shape);
	shape->set_self(rid);
	return rid;
}
RID NorthstarPhysicsServer3D::custom_shape_create() {
	ERR_FAIL_V(RID());
}

void NorthstarPhysicsServer3D::shape_set_data(RID p_shape, const Variant &p_data) {
	NorthstarShape3D *shape = shape_owner.get_or_null(p_shape);
	ERR_FAIL_NULL(shape);
	shape->set_data(p_data);
}

void NorthstarPhysicsServer3D::shape_set_custom_solver_bias(RID p_shape, real_t p_bias) {
	NorthstarShape3D *shape = shape_owner.get_or_null(p_shape);
	ERR_FAIL_NULL(shape);
	shape->set_custom_bias(p_bias);
}

PS3DE::ShapeType NorthstarPhysicsServer3D::shape_get_type(RID p_shape) const {
	const NorthstarShape3D *shape = shape_owner.get_or_null(p_shape);
	ERR_FAIL_NULL_V(shape, PS3DE::SHAPE_CUSTOM);
	return shape->get_type();
}

Variant NorthstarPhysicsServer3D::shape_get_data(RID p_shape) const {
	const NorthstarShape3D *shape = shape_owner.get_or_null(p_shape);
	ERR_FAIL_NULL_V(shape, Variant());
	ERR_FAIL_COND_V(!shape->is_configured(), Variant());
	return shape->get_data();
}

void NorthstarPhysicsServer3D::shape_set_margin(RID p_shape, real_t p_margin) {
}

real_t NorthstarPhysicsServer3D::shape_get_margin(RID p_shape) const {
	return 0.0;
}

real_t NorthstarPhysicsServer3D::shape_get_custom_solver_bias(RID p_shape) const {
	const NorthstarShape3D *shape = shape_owner.get_or_null(p_shape);
	ERR_FAIL_NULL_V(shape, 0);
	return shape->get_custom_bias();
}

RID NorthstarPhysicsServer3D::space_create() {
	NorthstarSpace3D *space = memnew(NorthstarSpace3D);
	RID id = space_owner.make_rid(space);
	space->set_self(id);
	RID area_id = area_create();
	NorthstarArea3D *area = area_owner.get_or_null(area_id);
	ERR_FAIL_NULL_V(area, RID());
	space->set_default_area(area);
	area->set_space(space);
	area->set_priority(-1);
	RID sgb = body_create();
	body_set_space(sgb, id);
	body_set_mode(sgb, PS3DE::BODY_MODE_STATIC);
	space->set_static_global_body(sgb);

	return id;
}

void NorthstarPhysicsServer3D::space_set_active(RID p_space, bool p_active) {
	NorthstarSpace3D *space = space_owner.get_or_null(p_space);
	ERR_FAIL_NULL(space);
	if (p_active) {
		active_spaces.insert(space);
	} else {
		active_spaces.erase(space);
	}
}

bool NorthstarPhysicsServer3D::space_is_active(RID p_space) const {
	NorthstarSpace3D *space = space_owner.get_or_null(p_space);
	ERR_FAIL_NULL_V(space, false);

	return active_spaces.has(space);
}

void NorthstarPhysicsServer3D::space_set_param(RID p_space, PS3DE::SpaceParameter p_param, real_t p_value) {
	NorthstarSpace3D *space = space_owner.get_or_null(p_space);
	ERR_FAIL_NULL(space);

	space->set_param(p_param, p_value);
}

real_t NorthstarPhysicsServer3D::space_get_param(RID p_space, PS3DE::SpaceParameter p_param) const {
	const NorthstarSpace3D *space = space_owner.get_or_null(p_space);
	ERR_FAIL_NULL_V(space, 0);
	return space->get_param(p_param);
}

PhysicsDirectSpaceState3D *NorthstarPhysicsServer3D::space_get_direct_state(RID p_space) {
	NorthstarSpace3D *space = space_owner.get_or_null(p_space);
	ERR_FAIL_NULL_V(space, nullptr);
	ERR_FAIL_COND_V_MSG((using_threads && !doing_sync) || space->is_locked(), nullptr, "Space state is inaccessible right now, wait for iteration or physics process notification.");

	return space->get_direct_state();
}

void NorthstarPhysicsServer3D::space_set_debug_contacts(RID p_space, int p_max_contacts) {
	NorthstarSpace3D *space = space_owner.get_or_null(p_space);
	ERR_FAIL_NULL(space);
	space->set_debug_contacts(p_max_contacts);
}

Vector<Vector3> NorthstarPhysicsServer3D::space_get_contacts(RID p_space) const {
	NorthstarSpace3D *space = space_owner.get_or_null(p_space);
	ERR_FAIL_NULL_V(space, Vector<Vector3>());
	return space->get_debug_contacts();
}

int NorthstarPhysicsServer3D::space_get_contact_count(RID p_space) const {
	NorthstarSpace3D *space = space_owner.get_or_null(p_space);
	ERR_FAIL_NULL_V(space, 0);
	return space->get_debug_contact_count();
}

RID NorthstarPhysicsServer3D::area_create() {
	NorthstarArea3D *area = memnew(NorthstarArea3D);
	RID rid = area_owner.make_rid(area);
	area->set_self(rid);
	return rid;
}

void NorthstarPhysicsServer3D::area_set_space(RID p_area, RID p_space) {
	NorthstarArea3D *area = area_owner.get_or_null(p_area);
	ERR_FAIL_NULL(area);

	NorthstarSpace3D *space = nullptr;
	if (p_space.is_valid()) {
		space = space_owner.get_or_null(p_space);
		ERR_FAIL_NULL(space);
	}

	if (area->get_space() == space) {
		return; //pointless
	}

	area->clear_constraints();
	area->set_space(space);
}

RID NorthstarPhysicsServer3D::area_get_space(RID p_area) const {
	NorthstarArea3D *area = area_owner.get_or_null(p_area);
	ERR_FAIL_NULL_V(area, RID());

	NorthstarSpace3D *space = area->get_space();
	if (!space) {
		return RID();
	}
	return space->get_self();
}

void NorthstarPhysicsServer3D::area_add_shape(RID p_area, RID p_shape, const Transform3D &p_transform, bool p_disabled) {
	NorthstarArea3D *area = area_owner.get_or_null(p_area);
	ERR_FAIL_NULL(area);

	NorthstarShape3D *shape = shape_owner.get_or_null(p_shape);
	ERR_FAIL_NULL(shape);

	area->add_shape(shape, p_transform, p_disabled);
}

void NorthstarPhysicsServer3D::area_set_shape(RID p_area, int p_shape_idx, RID p_shape) {
	NorthstarArea3D *area = area_owner.get_or_null(p_area);
	ERR_FAIL_NULL(area);

	NorthstarShape3D *shape = shape_owner.get_or_null(p_shape);
	ERR_FAIL_NULL(shape);
	ERR_FAIL_COND(!shape->is_configured());

	area->set_shape(p_shape_idx, shape);
}

void NorthstarPhysicsServer3D::area_set_shape_transform(RID p_area, int p_shape_idx, const Transform3D &p_transform) {
	NorthstarArea3D *area = area_owner.get_or_null(p_area);
	ERR_FAIL_NULL(area);

	area->set_shape_transform(p_shape_idx, p_transform);
}

int NorthstarPhysicsServer3D::area_get_shape_count(RID p_area) const {
	NorthstarArea3D *area = area_owner.get_or_null(p_area);
	ERR_FAIL_NULL_V(area, -1);

	return area->get_shape_count();
}

RID NorthstarPhysicsServer3D::area_get_shape(RID p_area, int p_shape_idx) const {
	NorthstarArea3D *area = area_owner.get_or_null(p_area);
	ERR_FAIL_NULL_V(area, RID());

	NorthstarShape3D *shape = area->get_shape(p_shape_idx);
	ERR_FAIL_NULL_V(shape, RID());

	return shape->get_self();
}

Transform3D NorthstarPhysicsServer3D::area_get_shape_transform(RID p_area, int p_shape_idx) const {
	NorthstarArea3D *area = area_owner.get_or_null(p_area);
	ERR_FAIL_NULL_V(area, Transform3D());

	return area->get_shape_transform(p_shape_idx);
}

void NorthstarPhysicsServer3D::area_remove_shape(RID p_area, int p_shape_idx) {
	NorthstarArea3D *area = area_owner.get_or_null(p_area);
	ERR_FAIL_NULL(area);

	area->remove_shape(p_shape_idx);
}

void NorthstarPhysicsServer3D::area_clear_shapes(RID p_area) {
	NorthstarArea3D *area = area_owner.get_or_null(p_area);
	ERR_FAIL_NULL(area);

	while (area->get_shape_count()) {
		area->remove_shape(0);
	}
}

void NorthstarPhysicsServer3D::area_set_shape_disabled(RID p_area, int p_shape_idx, bool p_disabled) {
	NorthstarArea3D *area = area_owner.get_or_null(p_area);
	ERR_FAIL_NULL(area);
	ERR_FAIL_INDEX(p_shape_idx, area->get_shape_count());
	FLUSH_QUERY_CHECK(area);
	area->set_shape_disabled(p_shape_idx, p_disabled);
}

void NorthstarPhysicsServer3D::area_attach_object_instance_id(RID p_area, ObjectID p_id) {
	if (space_owner.owns(p_area)) {
		NorthstarSpace3D *space = space_owner.get_or_null(p_area);
		p_area = space->get_default_area()->get_self();
	}
	NorthstarArea3D *area = area_owner.get_or_null(p_area);
	ERR_FAIL_NULL(area);
	area->set_instance_id(p_id);
}

ObjectID NorthstarPhysicsServer3D::area_get_object_instance_id(RID p_area) const {
	if (space_owner.owns(p_area)) {
		NorthstarSpace3D *space = space_owner.get_or_null(p_area);
		p_area = space->get_default_area()->get_self();
	}
	NorthstarArea3D *area = area_owner.get_or_null(p_area);
	ERR_FAIL_NULL_V(area, ObjectID());
	return area->get_instance_id();
}

void NorthstarPhysicsServer3D::area_set_param(RID p_area, PS3DE::AreaParameter p_param, const Variant &p_value) {
	if (space_owner.owns(p_area)) {
		NorthstarSpace3D *space = space_owner.get_or_null(p_area);
		p_area = space->get_default_area()->get_self();
	}
	NorthstarArea3D *area = area_owner.get_or_null(p_area);
	ERR_FAIL_NULL(area);
	area->set_param(p_param, p_value);
}

void NorthstarPhysicsServer3D::area_set_transform(RID p_area, const Transform3D &p_transform) {
	NorthstarArea3D *area = area_owner.get_or_null(p_area);
	ERR_FAIL_NULL(area);
	area->set_transform(p_transform);
}

Variant NorthstarPhysicsServer3D::area_get_param(RID p_area, PS3DE::AreaParameter p_param) const {
	if (space_owner.owns(p_area)) {
		NorthstarSpace3D *space = space_owner.get_or_null(p_area);
		p_area = space->get_default_area()->get_self();
	}
	NorthstarArea3D *area = area_owner.get_or_null(p_area);
	ERR_FAIL_NULL_V(area, Variant());

	return area->get_param(p_param);
}

Transform3D NorthstarPhysicsServer3D::area_get_transform(RID p_area) const {
	NorthstarArea3D *area = area_owner.get_or_null(p_area);
	ERR_FAIL_NULL_V(area, Transform3D());

	return area->get_transform();
}

void NorthstarPhysicsServer3D::area_set_collision_layer(RID p_area, uint32_t p_layer) {
	NorthstarArea3D *area = area_owner.get_or_null(p_area);
	ERR_FAIL_NULL(area);

	area->set_collision_layer(p_layer);
}

uint32_t NorthstarPhysicsServer3D::area_get_collision_layer(RID p_area) const {
	NorthstarArea3D *area = area_owner.get_or_null(p_area);
	ERR_FAIL_NULL_V(area, 0);

	return area->get_collision_layer();
}

void NorthstarPhysicsServer3D::area_set_collision_mask(RID p_area, uint32_t p_mask) {
	NorthstarArea3D *area = area_owner.get_or_null(p_area);
	ERR_FAIL_NULL(area);

	area->set_collision_mask(p_mask);
}

uint32_t NorthstarPhysicsServer3D::area_get_collision_mask(RID p_area) const {
	NorthstarArea3D *area = area_owner.get_or_null(p_area);
	ERR_FAIL_NULL_V(area, 0);

	return area->get_collision_mask();
}

void NorthstarPhysicsServer3D::area_set_monitorable(RID p_area, bool p_monitorable) {
	NorthstarArea3D *area = area_owner.get_or_null(p_area);
	ERR_FAIL_NULL(area);
	FLUSH_QUERY_CHECK(area);

	area->set_monitorable(p_monitorable);
}

void NorthstarPhysicsServer3D::area_set_monitor_callback(RID p_area, const Callable &p_callback) {
	NorthstarArea3D *area = area_owner.get_or_null(p_area);
	ERR_FAIL_NULL(area);

	area->set_monitor_callback(p_callback.is_valid() ? p_callback : Callable());
}

void NorthstarPhysicsServer3D::area_set_ray_pickable(RID p_area, bool p_enable) {
	NorthstarArea3D *area = area_owner.get_or_null(p_area);
	ERR_FAIL_NULL(area);

	area->set_ray_pickable(p_enable);
}

void NorthstarPhysicsServer3D::area_set_area_monitor_callback(RID p_area, const Callable &p_callback) {
	NorthstarArea3D *area = area_owner.get_or_null(p_area);
	ERR_FAIL_NULL(area);

	area->set_area_monitor_callback(p_callback.is_valid() ? p_callback : Callable());
}

/* BODY API */

RID NorthstarPhysicsServer3D::body_create() {
	NorthstarBody3D *body = memnew(NorthstarBody3D);
	RID rid = body_owner.make_rid(body);
	body->set_self(rid);
	return rid;
}

void NorthstarPhysicsServer3D::body_set_space(RID p_body, RID p_space) {
	NorthstarBody3D *body = body_owner.get_or_null(p_body);
	ERR_FAIL_NULL(body);

	NorthstarSpace3D *space = nullptr;
	if (p_space.is_valid()) {
		space = space_owner.get_or_null(p_space);
		ERR_FAIL_NULL(space);
	}

	if (body->get_space() == space) {
		return; //pointless
	}

	body->clear_constraint_map();
	body->set_space(space);
}

RID NorthstarPhysicsServer3D::body_get_space(RID p_body) const {
	NorthstarBody3D *body = body_owner.get_or_null(p_body);
	ERR_FAIL_NULL_V(body, RID());

	NorthstarSpace3D *space = body->get_space();
	if (!space) {
		return RID();
	}
	return space->get_self();
}

void NorthstarPhysicsServer3D::body_set_mode(RID p_body, PS3DE::BodyMode p_mode) {
	NorthstarBody3D *body = body_owner.get_or_null(p_body);
	ERR_FAIL_NULL(body);

	body->set_mode(p_mode);
}

PS3DE::BodyMode NorthstarPhysicsServer3D::body_get_mode(RID p_body) const {
	NorthstarBody3D *body = body_owner.get_or_null(p_body);
	ERR_FAIL_NULL_V(body, PS3DE::BODY_MODE_STATIC);

	return body->get_mode();
}

void NorthstarPhysicsServer3D::body_add_shape(RID p_body, RID p_shape, const Transform3D &p_transform, bool p_disabled) {
	NorthstarBody3D *body = body_owner.get_or_null(p_body);
	ERR_FAIL_NULL(body);

	NorthstarShape3D *shape = shape_owner.get_or_null(p_shape);
	ERR_FAIL_NULL(shape);

	body->add_shape(shape, p_transform, p_disabled);
}

void NorthstarPhysicsServer3D::body_set_shape(RID p_body, int p_shape_idx, RID p_shape) {
	NorthstarBody3D *body = body_owner.get_or_null(p_body);
	ERR_FAIL_NULL(body);

	NorthstarShape3D *shape = shape_owner.get_or_null(p_shape);
	ERR_FAIL_NULL(shape);
	ERR_FAIL_COND(!shape->is_configured());

	body->set_shape(p_shape_idx, shape);
}
void NorthstarPhysicsServer3D::body_set_shape_transform(RID p_body, int p_shape_idx, const Transform3D &p_transform) {
	NorthstarBody3D *body = body_owner.get_or_null(p_body);
	ERR_FAIL_NULL(body);

	body->set_shape_transform(p_shape_idx, p_transform);
}

int NorthstarPhysicsServer3D::body_get_shape_count(RID p_body) const {
	NorthstarBody3D *body = body_owner.get_or_null(p_body);
	ERR_FAIL_NULL_V(body, -1);

	return body->get_shape_count();
}

RID NorthstarPhysicsServer3D::body_get_shape(RID p_body, int p_shape_idx) const {
	NorthstarBody3D *body = body_owner.get_or_null(p_body);
	ERR_FAIL_NULL_V(body, RID());

	NorthstarShape3D *shape = body->get_shape(p_shape_idx);
	ERR_FAIL_NULL_V(shape, RID());

	return shape->get_self();
}

void NorthstarPhysicsServer3D::body_set_shape_disabled(RID p_body, int p_shape_idx, bool p_disabled) {
	NorthstarBody3D *body = body_owner.get_or_null(p_body);
	ERR_FAIL_NULL(body);
	ERR_FAIL_INDEX(p_shape_idx, body->get_shape_count());
	FLUSH_QUERY_CHECK(body);

	body->set_shape_disabled(p_shape_idx, p_disabled);
}

Transform3D NorthstarPhysicsServer3D::body_get_shape_transform(RID p_body, int p_shape_idx) const {
	NorthstarBody3D *body = body_owner.get_or_null(p_body);
	ERR_FAIL_NULL_V(body, Transform3D());

	return body->get_shape_transform(p_shape_idx);
}

void NorthstarPhysicsServer3D::body_remove_shape(RID p_body, int p_shape_idx) {
	NorthstarBody3D *body = body_owner.get_or_null(p_body);
	ERR_FAIL_NULL(body);

	body->remove_shape(p_shape_idx);
}

void NorthstarPhysicsServer3D::body_clear_shapes(RID p_body) {
	NorthstarBody3D *body = body_owner.get_or_null(p_body);
	ERR_FAIL_NULL(body);

	while (body->get_shape_count()) {
		body->remove_shape(0);
	}
}

void NorthstarPhysicsServer3D::body_set_enable_continuous_collision_detection(RID p_body, bool p_enable) {
	NorthstarBody3D *body = body_owner.get_or_null(p_body);
	ERR_FAIL_NULL(body);

	body->set_continuous_collision_detection(p_enable);
}

bool NorthstarPhysicsServer3D::body_is_continuous_collision_detection_enabled(RID p_body) const {
	NorthstarBody3D *body = body_owner.get_or_null(p_body);
	ERR_FAIL_NULL_V(body, false);

	return body->is_continuous_collision_detection_enabled();
}

void NorthstarPhysicsServer3D::body_set_collision_layer(RID p_body, uint32_t p_layer) {
	NorthstarBody3D *body = body_owner.get_or_null(p_body);
	ERR_FAIL_NULL(body);

	body->set_collision_layer(p_layer);
}

uint32_t NorthstarPhysicsServer3D::body_get_collision_layer(RID p_body) const {
	const NorthstarBody3D *body = body_owner.get_or_null(p_body);
	ERR_FAIL_NULL_V(body, 0);

	return body->get_collision_layer();
}

void NorthstarPhysicsServer3D::body_set_collision_mask(RID p_body, uint32_t p_mask) {
	NorthstarBody3D *body = body_owner.get_or_null(p_body);
	ERR_FAIL_NULL(body);

	body->set_collision_mask(p_mask);
}

uint32_t NorthstarPhysicsServer3D::body_get_collision_mask(RID p_body) const {
	const NorthstarBody3D *body = body_owner.get_or_null(p_body);
	ERR_FAIL_NULL_V(body, 0);

	return body->get_collision_mask();
}

void NorthstarPhysicsServer3D::body_set_collision_priority(RID p_body, real_t p_priority) {
	NorthstarBody3D *body = body_owner.get_or_null(p_body);
	ERR_FAIL_NULL(body);

	body->set_collision_priority(p_priority);
}

real_t NorthstarPhysicsServer3D::body_get_collision_priority(RID p_body) const {
	const NorthstarBody3D *body = body_owner.get_or_null(p_body);
	ERR_FAIL_NULL_V(body, 0);

	return body->get_collision_priority();
}

void NorthstarPhysicsServer3D::body_attach_object_instance_id(RID p_body, ObjectID p_id) {
	NorthstarBody3D *body = body_owner.get_or_null(p_body);
	if (body) {
		body->set_instance_id(p_id);
		return;
	}

	NorthstarSoftBody3D *soft_body = soft_body_owner.get_or_null(p_body);
	if (soft_body) {
		soft_body->set_instance_id(p_id);
		return;
	}

	ERR_FAIL_MSG("Invalid ID.");
}

ObjectID NorthstarPhysicsServer3D::body_get_object_instance_id(RID p_body) const {
	NorthstarBody3D *body = body_owner.get_or_null(p_body);
	ERR_FAIL_NULL_V(body, ObjectID());

	return body->get_instance_id();
}

void NorthstarPhysicsServer3D::body_set_user_flags(RID p_body, uint32_t p_flags) {
	NorthstarBody3D *body = body_owner.get_or_null(p_body);
	ERR_FAIL_NULL(body);
}

uint32_t NorthstarPhysicsServer3D::body_get_user_flags(RID p_body) const {
	NorthstarBody3D *body = body_owner.get_or_null(p_body);
	ERR_FAIL_NULL_V(body, 0);

	return 0;
}

void NorthstarPhysicsServer3D::body_set_param(RID p_body, PS3DE::BodyParameter p_param, const Variant &p_value) {
	NorthstarBody3D *body = body_owner.get_or_null(p_body);
	ERR_FAIL_NULL(body);

	body->set_param(p_param, p_value);
}

Variant NorthstarPhysicsServer3D::body_get_param(RID p_body, PS3DE::BodyParameter p_param) const {
	NorthstarBody3D *body = body_owner.get_or_null(p_body);
	ERR_FAIL_NULL_V(body, 0);

	return body->get_param(p_param);
}

void NorthstarPhysicsServer3D::body_reset_mass_properties(RID p_body) {
	NorthstarBody3D *body = body_owner.get_or_null(p_body);
	ERR_FAIL_NULL(body);

	return body->reset_mass_properties();
}

void NorthstarPhysicsServer3D::body_set_state(RID p_body, PS3DE::BodyState p_state, const Variant &p_variant) {
	NorthstarBody3D *body = body_owner.get_or_null(p_body);
	ERR_FAIL_NULL(body);

	body->set_state(p_state, p_variant);
}

Variant NorthstarPhysicsServer3D::body_get_state(RID p_body, PS3DE::BodyState p_state) const {
	NorthstarBody3D *body = body_owner.get_or_null(p_body);
	ERR_FAIL_NULL_V(body, Variant());

	return body->get_state(p_state);
}

void NorthstarPhysicsServer3D::body_apply_central_impulse(RID p_body, const Vector3 &p_impulse) {
	NorthstarBody3D *body = body_owner.get_or_null(p_body);
	ERR_FAIL_NULL(body);

	_update_shapes();

	body->apply_central_impulse(p_impulse);
	body->wakeup();
}

void NorthstarPhysicsServer3D::body_apply_impulse(RID p_body, const Vector3 &p_impulse, const Vector3 &p_position) {
	NorthstarBody3D *body = body_owner.get_or_null(p_body);
	ERR_FAIL_NULL(body);

	_update_shapes();

	body->apply_impulse(p_impulse, p_position);
	body->wakeup();
}

void NorthstarPhysicsServer3D::body_apply_torque_impulse(RID p_body, const Vector3 &p_impulse) {
	NorthstarBody3D *body = body_owner.get_or_null(p_body);
	ERR_FAIL_NULL(body);

	_update_shapes();

	body->apply_torque_impulse(p_impulse);
	body->wakeup();
}

void NorthstarPhysicsServer3D::body_apply_central_force(RID p_body, const Vector3 &p_force) {
	NorthstarBody3D *body = body_owner.get_or_null(p_body);
	ERR_FAIL_NULL(body);

	body->apply_central_force(p_force);
	body->wakeup();
}

void NorthstarPhysicsServer3D::body_apply_force(RID p_body, const Vector3 &p_force, const Vector3 &p_position) {
	NorthstarBody3D *body = body_owner.get_or_null(p_body);
	ERR_FAIL_NULL(body);

	body->apply_force(p_force, p_position);
	body->wakeup();
}

void NorthstarPhysicsServer3D::soft_body_apply_point_impulse(RID p_body, int p_point_index, const Vector3 &p_impulse) {
	NorthstarSoftBody3D *soft_body = soft_body_owner.get_or_null(p_body);
	ERR_FAIL_NULL(soft_body);

	soft_body->apply_node_impulse(p_point_index, p_impulse);
}

void NorthstarPhysicsServer3D::soft_body_apply_point_force(RID p_body, int p_point_index, const Vector3 &p_force) {
	NorthstarSoftBody3D *soft_body = soft_body_owner.get_or_null(p_body);
	ERR_FAIL_NULL(soft_body);

	soft_body->apply_node_force(p_point_index, p_force);
}

void NorthstarPhysicsServer3D::soft_body_apply_central_impulse(RID p_body, const Vector3 &p_impulse) {
	NorthstarSoftBody3D *soft_body = soft_body_owner.get_or_null(p_body);
	ERR_FAIL_NULL(soft_body);

	soft_body->apply_central_impulse(p_impulse);
}

void NorthstarPhysicsServer3D::soft_body_apply_central_force(RID p_body, const Vector3 &p_force) {
	NorthstarSoftBody3D *soft_body = soft_body_owner.get_or_null(p_body);
	ERR_FAIL_NULL(soft_body);

	soft_body->apply_central_force(p_force);
}

void NorthstarPhysicsServer3D::body_apply_torque(RID p_body, const Vector3 &p_torque) {
	NorthstarBody3D *body = body_owner.get_or_null(p_body);
	ERR_FAIL_NULL(body);

	body->apply_torque(p_torque);
	body->wakeup();
}

void NorthstarPhysicsServer3D::body_add_constant_central_force(RID p_body, const Vector3 &p_force) {
	NorthstarBody3D *body = body_owner.get_or_null(p_body);
	ERR_FAIL_NULL(body);

	body->add_constant_central_force(p_force);
	body->wakeup();
}

void NorthstarPhysicsServer3D::body_add_constant_force(RID p_body, const Vector3 &p_force, const Vector3 &p_position) {
	NorthstarBody3D *body = body_owner.get_or_null(p_body);
	ERR_FAIL_NULL(body);

	body->add_constant_force(p_force, p_position);
	body->wakeup();
}

void NorthstarPhysicsServer3D::body_add_constant_torque(RID p_body, const Vector3 &p_torque) {
	NorthstarBody3D *body = body_owner.get_or_null(p_body);
	ERR_FAIL_NULL(body);

	body->add_constant_torque(p_torque);
	body->wakeup();
}

void NorthstarPhysicsServer3D::body_set_constant_force(RID p_body, const Vector3 &p_force) {
	NorthstarBody3D *body = body_owner.get_or_null(p_body);
	ERR_FAIL_NULL(body);

	body->set_constant_force(p_force);
	if (!p_force.is_zero_approx()) {
		body->wakeup();
	}
}

Vector3 NorthstarPhysicsServer3D::body_get_constant_force(RID p_body) const {
	NorthstarBody3D *body = body_owner.get_or_null(p_body);
	ERR_FAIL_NULL_V(body, Vector3());
	return body->get_constant_force();
}

void NorthstarPhysicsServer3D::body_set_constant_torque(RID p_body, const Vector3 &p_torque) {
	NorthstarBody3D *body = body_owner.get_or_null(p_body);
	ERR_FAIL_NULL(body);

	body->set_constant_torque(p_torque);
	if (!p_torque.is_zero_approx()) {
		body->wakeup();
	}
}

Vector3 NorthstarPhysicsServer3D::body_get_constant_torque(RID p_body) const {
	NorthstarBody3D *body = body_owner.get_or_null(p_body);
	ERR_FAIL_NULL_V(body, Vector3());

	return body->get_constant_torque();
}

void NorthstarPhysicsServer3D::body_set_axis_velocity(RID p_body, const Vector3 &p_axis_velocity) {
	NorthstarBody3D *body = body_owner.get_or_null(p_body);
	ERR_FAIL_NULL(body);

	_update_shapes();

	Vector3 v = body->get_linear_velocity();
	Vector3 axis = p_axis_velocity.normalized();
	v -= axis * axis.dot(v);
	v += p_axis_velocity;
	body->set_linear_velocity(v);
	body->wakeup();
}

void NorthstarPhysicsServer3D::body_set_axis_lock(RID p_body, PS3DE::BodyAxis p_axis, bool p_lock) {
	NorthstarBody3D *body = body_owner.get_or_null(p_body);
	ERR_FAIL_NULL(body);

	body->set_axis_lock(p_axis, p_lock);
	body->wakeup();
}

bool NorthstarPhysicsServer3D::body_is_axis_locked(RID p_body, PS3DE::BodyAxis p_axis) const {
	const NorthstarBody3D *body = body_owner.get_or_null(p_body);
	ERR_FAIL_NULL_V(body, false);
	return body->is_axis_locked(p_axis);
}

void NorthstarPhysicsServer3D::body_add_collision_exception(RID p_body, RID p_body_b) {
	NorthstarBody3D *body = body_owner.get_or_null(p_body);
	ERR_FAIL_NULL(body);

	body->add_exception(p_body_b);
	body->wakeup();
}

void NorthstarPhysicsServer3D::body_remove_collision_exception(RID p_body, RID p_body_b) {
	NorthstarBody3D *body = body_owner.get_or_null(p_body);
	ERR_FAIL_NULL(body);

	body->remove_exception(p_body_b);
	body->wakeup();
}

void NorthstarPhysicsServer3D::body_get_collision_exceptions(RID p_body, List<RID> *p_exceptions) {
	NorthstarBody3D *body = body_owner.get_or_null(p_body);
	ERR_FAIL_NULL(body);

	for (int i = 0; i < body->get_exceptions().size(); i++) {
		p_exceptions->push_back(body->get_exceptions()[i]);
	}
}

void NorthstarPhysicsServer3D::body_set_contacts_reported_depth_threshold(RID p_body, real_t p_threshold) {
	NorthstarBody3D *body = body_owner.get_or_null(p_body);
	ERR_FAIL_NULL(body);
}

real_t NorthstarPhysicsServer3D::body_get_contacts_reported_depth_threshold(RID p_body) const {
	NorthstarBody3D *body = body_owner.get_or_null(p_body);
	ERR_FAIL_NULL_V(body, 0);
	return 0;
}

void NorthstarPhysicsServer3D::body_set_omit_force_integration(RID p_body, bool p_omit) {
	NorthstarBody3D *body = body_owner.get_or_null(p_body);
	ERR_FAIL_NULL(body);

	body->set_omit_force_integration(p_omit);
}

bool NorthstarPhysicsServer3D::body_is_omitting_force_integration(RID p_body) const {
	NorthstarBody3D *body = body_owner.get_or_null(p_body);
	ERR_FAIL_NULL_V(body, false);
	return body->get_omit_force_integration();
}

void NorthstarPhysicsServer3D::body_set_max_contacts_reported(RID p_body, int p_contacts) {
	NorthstarBody3D *body = body_owner.get_or_null(p_body);
	ERR_FAIL_NULL(body);
	body->set_max_contacts_reported(p_contacts);
}

int NorthstarPhysicsServer3D::body_get_max_contacts_reported(RID p_body) const {
	NorthstarBody3D *body = body_owner.get_or_null(p_body);
	ERR_FAIL_NULL_V(body, -1);
	return body->get_max_contacts_reported();
}

void NorthstarPhysicsServer3D::body_set_state_sync_callback(RID p_body, const Callable &p_callable) {
	NorthstarBody3D *body = body_owner.get_or_null(p_body);
	ERR_FAIL_NULL(body);
	body->set_state_sync_callback(p_callable);
}

void NorthstarPhysicsServer3D::body_set_force_integration_callback(RID p_body, const Callable &p_callable, const Variant &p_udata) {
	NorthstarBody3D *body = body_owner.get_or_null(p_body);
	ERR_FAIL_NULL(body);
	body->set_force_integration_callback(p_callable, p_udata);
}

void NorthstarPhysicsServer3D::body_set_ray_pickable(RID p_body, bool p_enable) {
	NorthstarBody3D *body = body_owner.get_or_null(p_body);
	ERR_FAIL_NULL(body);
	body->set_ray_pickable(p_enable);
}

bool NorthstarPhysicsServer3D::body_test_motion(RID p_body, const PS3DT::MotionParameters &p_parameters, PS3DT::MotionResult *r_result) {
	NorthstarBody3D *body = body_owner.get_or_null(p_body);
	ERR_FAIL_NULL_V(body, false);
	ERR_FAIL_NULL_V(body->get_space(), false);
	ERR_FAIL_COND_V(body->get_space()->is_locked(), false);

	_update_shapes();

	return body->get_space()->test_body_motion(body, p_parameters, r_result);
}

PhysicsDirectBodyState3D *NorthstarPhysicsServer3D::body_get_direct_state(RID p_body) {
	ERR_FAIL_COND_V_MSG((using_threads && !doing_sync), nullptr, "Body state is inaccessible right now, wait for iteration or physics process notification.");

	if (!body_owner.owns(p_body)) {
		return nullptr;
	}

	NorthstarBody3D *body = body_owner.get_or_null(p_body);
	ERR_FAIL_NULL_V(body, nullptr);

	if (!body->get_space()) {
		return nullptr;
	}

	ERR_FAIL_COND_V_MSG(body->get_space()->is_locked(), nullptr, "Body state is inaccessible right now, wait for iteration or physics process notification.");

	return body->get_direct_state();
}

/* SOFT BODY */

RID NorthstarPhysicsServer3D::soft_body_create() {
	NorthstarSoftBody3D *soft_body = memnew(NorthstarSoftBody3D);
	RID rid = soft_body_owner.make_rid(soft_body);
	soft_body->set_self(rid);
	return rid;
}

void NorthstarPhysicsServer3D::soft_body_update_rendering_server(RID p_body, RequiredParam<PhysicsServer3DRenderingServerHandler> p_rendering_server_handler) {
	NorthstarSoftBody3D *soft_body = soft_body_owner.get_or_null(p_body);
	ERR_FAIL_NULL(soft_body);
	EXTRACT_PARAM_OR_FAIL(rendering_server_handler, p_rendering_server_handler);

	soft_body->update_rendering_server(rendering_server_handler);
}

void NorthstarPhysicsServer3D::soft_body_set_space(RID p_body, RID p_space) {
	NorthstarSoftBody3D *soft_body = soft_body_owner.get_or_null(p_body);
	ERR_FAIL_NULL(soft_body);

	NorthstarSpace3D *space = nullptr;
	if (p_space.is_valid()) {
		space = space_owner.get_or_null(p_space);
		ERR_FAIL_NULL(space);
	}

	if (soft_body->get_space() == space) {
		return;
	}

	soft_body->set_space(space);
}

RID NorthstarPhysicsServer3D::soft_body_get_space(RID p_body) const {
	NorthstarSoftBody3D *soft_body = soft_body_owner.get_or_null(p_body);
	ERR_FAIL_NULL_V(soft_body, RID());

	NorthstarSpace3D *space = soft_body->get_space();
	if (!space) {
		return RID();
	}
	return space->get_self();
}

void NorthstarPhysicsServer3D::soft_body_set_collision_layer(RID p_body, uint32_t p_layer) {
	NorthstarSoftBody3D *soft_body = soft_body_owner.get_or_null(p_body);
	ERR_FAIL_NULL(soft_body);

	soft_body->set_collision_layer(p_layer);
}

uint32_t NorthstarPhysicsServer3D::soft_body_get_collision_layer(RID p_body) const {
	NorthstarSoftBody3D *soft_body = soft_body_owner.get_or_null(p_body);
	ERR_FAIL_NULL_V(soft_body, 0);

	return soft_body->get_collision_layer();
}

void NorthstarPhysicsServer3D::soft_body_set_collision_mask(RID p_body, uint32_t p_mask) {
	NorthstarSoftBody3D *soft_body = soft_body_owner.get_or_null(p_body);
	ERR_FAIL_NULL(soft_body);

	soft_body->set_collision_mask(p_mask);
}

uint32_t NorthstarPhysicsServer3D::soft_body_get_collision_mask(RID p_body) const {
	NorthstarSoftBody3D *soft_body = soft_body_owner.get_or_null(p_body);
	ERR_FAIL_NULL_V(soft_body, 0);

	return soft_body->get_collision_mask();
}

void NorthstarPhysicsServer3D::soft_body_add_collision_exception(RID p_body, RID p_body_b) {
	NorthstarSoftBody3D *soft_body = soft_body_owner.get_or_null(p_body);
	ERR_FAIL_NULL(soft_body);

	soft_body->add_exception(p_body_b);
}

void NorthstarPhysicsServer3D::soft_body_remove_collision_exception(RID p_body, RID p_body_b) {
	NorthstarSoftBody3D *soft_body = soft_body_owner.get_or_null(p_body);
	ERR_FAIL_NULL(soft_body);

	soft_body->remove_exception(p_body_b);
}

void NorthstarPhysicsServer3D::soft_body_get_collision_exceptions(RID p_body, List<RID> *p_exceptions) {
	NorthstarSoftBody3D *soft_body = soft_body_owner.get_or_null(p_body);
	ERR_FAIL_NULL(soft_body);

	for (int i = 0; i < soft_body->get_exceptions().size(); i++) {
		p_exceptions->push_back(soft_body->get_exceptions()[i]);
	}
}

void NorthstarPhysicsServer3D::soft_body_set_state(RID p_body, PS3DE::BodyState p_state, const Variant &p_variant) {
	NorthstarSoftBody3D *soft_body = soft_body_owner.get_or_null(p_body);
	ERR_FAIL_NULL(soft_body);

	soft_body->set_state(p_state, p_variant);
}

Variant NorthstarPhysicsServer3D::soft_body_get_state(RID p_body, PS3DE::BodyState p_state) const {
	NorthstarSoftBody3D *soft_body = soft_body_owner.get_or_null(p_body);
	ERR_FAIL_NULL_V(soft_body, Variant());

	return soft_body->get_state(p_state);
}

void NorthstarPhysicsServer3D::soft_body_set_transform(RID p_body, const Transform3D &p_transform) {
	NorthstarSoftBody3D *soft_body = soft_body_owner.get_or_null(p_body);
	ERR_FAIL_NULL(soft_body);

	soft_body->set_state(PS3DE::BODY_STATE_TRANSFORM, p_transform);
}

void NorthstarPhysicsServer3D::soft_body_set_ray_pickable(RID p_body, bool p_enable) {
	NorthstarSoftBody3D *soft_body = soft_body_owner.get_or_null(p_body);
	ERR_FAIL_NULL(soft_body);

	soft_body->set_ray_pickable(p_enable);
}

void NorthstarPhysicsServer3D::soft_body_set_simulation_precision(RID p_body, int p_simulation_precision) {
	NorthstarSoftBody3D *soft_body = soft_body_owner.get_or_null(p_body);
	ERR_FAIL_NULL(soft_body);

	soft_body->set_iteration_count(p_simulation_precision);
}

int NorthstarPhysicsServer3D::soft_body_get_simulation_precision(RID p_body) const {
	NorthstarSoftBody3D *soft_body = soft_body_owner.get_or_null(p_body);
	ERR_FAIL_NULL_V(soft_body, 0.f);

	return soft_body->get_iteration_count();
}

void NorthstarPhysicsServer3D::soft_body_set_total_mass(RID p_body, real_t p_total_mass) {
	NorthstarSoftBody3D *soft_body = soft_body_owner.get_or_null(p_body);
	ERR_FAIL_NULL(soft_body);

	soft_body->set_total_mass(p_total_mass);
}

real_t NorthstarPhysicsServer3D::soft_body_get_total_mass(RID p_body) const {
	NorthstarSoftBody3D *soft_body = soft_body_owner.get_or_null(p_body);
	ERR_FAIL_NULL_V(soft_body, 0.f);

	return soft_body->get_total_mass();
}

void NorthstarPhysicsServer3D::soft_body_set_linear_stiffness(RID p_body, real_t p_stiffness) {
	NorthstarSoftBody3D *soft_body = soft_body_owner.get_or_null(p_body);
	ERR_FAIL_NULL(soft_body);

	soft_body->set_linear_stiffness(p_stiffness);
}

real_t NorthstarPhysicsServer3D::soft_body_get_linear_stiffness(RID p_body) const {
	NorthstarSoftBody3D *soft_body = soft_body_owner.get_or_null(p_body);
	ERR_FAIL_NULL_V(soft_body, 0.f);

	return soft_body->get_linear_stiffness();
}

void NorthstarPhysicsServer3D::soft_body_set_shrinking_factor(RID p_body, real_t p_shrinking_factor) {
	NorthstarSoftBody3D *soft_body = soft_body_owner.get_or_null(p_body);
	ERR_FAIL_NULL(soft_body);

	soft_body->set_shrinking_factor(p_shrinking_factor);
}

real_t NorthstarPhysicsServer3D::soft_body_get_shrinking_factor(RID p_body) const {
	NorthstarSoftBody3D *soft_body = soft_body_owner.get_or_null(p_body);
	ERR_FAIL_NULL_V(soft_body, 0.f);

	return soft_body->get_shrinking_factor();
}

void NorthstarPhysicsServer3D::soft_body_set_pressure_coefficient(RID p_body, real_t p_pressure_coefficient) {
	NorthstarSoftBody3D *soft_body = soft_body_owner.get_or_null(p_body);
	ERR_FAIL_NULL(soft_body);

	soft_body->set_pressure_coefficient(p_pressure_coefficient);
}

real_t NorthstarPhysicsServer3D::soft_body_get_pressure_coefficient(RID p_body) const {
	NorthstarSoftBody3D *soft_body = soft_body_owner.get_or_null(p_body);
	ERR_FAIL_NULL_V(soft_body, 0.f);

	return soft_body->get_pressure_coefficient();
}

void NorthstarPhysicsServer3D::soft_body_set_damping_coefficient(RID p_body, real_t p_damping_coefficient) {
	NorthstarSoftBody3D *soft_body = soft_body_owner.get_or_null(p_body);
	ERR_FAIL_NULL(soft_body);

	soft_body->set_damping_coefficient(p_damping_coefficient);
}

real_t NorthstarPhysicsServer3D::soft_body_get_damping_coefficient(RID p_body) const {
	NorthstarSoftBody3D *soft_body = soft_body_owner.get_or_null(p_body);
	ERR_FAIL_NULL_V(soft_body, 0.f);

	return soft_body->get_damping_coefficient();
}

void NorthstarPhysicsServer3D::soft_body_set_drag_coefficient(RID p_body, real_t p_drag_coefficient) {
	NorthstarSoftBody3D *soft_body = soft_body_owner.get_or_null(p_body);
	ERR_FAIL_NULL(soft_body);

	soft_body->set_drag_coefficient(p_drag_coefficient);
}

real_t NorthstarPhysicsServer3D::soft_body_get_drag_coefficient(RID p_body) const {
	NorthstarSoftBody3D *soft_body = soft_body_owner.get_or_null(p_body);
	ERR_FAIL_NULL_V(soft_body, 0.f);

	return soft_body->get_drag_coefficient();
}

void NorthstarPhysicsServer3D::soft_body_set_mesh(RID p_body, RID p_mesh) {
	NorthstarSoftBody3D *soft_body = soft_body_owner.get_or_null(p_body);
	ERR_FAIL_NULL(soft_body);

	soft_body->set_mesh(p_mesh);
}

AABB NorthstarPhysicsServer3D::soft_body_get_bounds(RID p_body) const {
	NorthstarSoftBody3D *soft_body = soft_body_owner.get_or_null(p_body);
	ERR_FAIL_NULL_V(soft_body, AABB());

	return soft_body->get_bounds();
}

void NorthstarPhysicsServer3D::soft_body_move_point(RID p_body, int p_point_index, const Vector3 &p_global_position) {
	NorthstarSoftBody3D *soft_body = soft_body_owner.get_or_null(p_body);
	ERR_FAIL_NULL(soft_body);

	soft_body->set_vertex_position(p_point_index, p_global_position);
}

Vector3 NorthstarPhysicsServer3D::soft_body_get_point_global_position(RID p_body, int p_point_index) const {
	NorthstarSoftBody3D *soft_body = soft_body_owner.get_or_null(p_body);
	ERR_FAIL_NULL_V(soft_body, Vector3());

	return soft_body->get_vertex_position(p_point_index);
}

void NorthstarPhysicsServer3D::soft_body_remove_all_pinned_points(RID p_body) {
	NorthstarSoftBody3D *soft_body = soft_body_owner.get_or_null(p_body);
	ERR_FAIL_NULL(soft_body);

	soft_body->unpin_all_vertices();
}

void NorthstarPhysicsServer3D::soft_body_pin_point(RID p_body, int p_point_index, bool p_pin) {
	NorthstarSoftBody3D *soft_body = soft_body_owner.get_or_null(p_body);
	ERR_FAIL_NULL(soft_body);

	if (p_pin) {
		soft_body->pin_vertex(p_point_index);
	} else {
		soft_body->unpin_vertex(p_point_index);
	}
}

bool NorthstarPhysicsServer3D::soft_body_is_point_pinned(RID p_body, int p_point_index) const {
	NorthstarSoftBody3D *soft_body = soft_body_owner.get_or_null(p_body);
	ERR_FAIL_NULL_V(soft_body, false);

	return soft_body->is_vertex_pinned(p_point_index);
}

/* JOINT API */

RID NorthstarPhysicsServer3D::joint_create() {
	NorthstarJoint3D *joint = memnew(NorthstarJoint3D);
	RID rid = joint_owner.make_rid(joint);
	joint->set_self(rid);
	return rid;
}

void NorthstarPhysicsServer3D::joint_clear(RID p_joint) {
	NorthstarJoint3D *joint = joint_owner.get_or_null(p_joint);
	ERR_FAIL_NULL(joint);
	if (joint->get_type() != PS3DE::JOINT_TYPE_MAX) {
		NorthstarJoint3D *empty_joint = memnew(NorthstarJoint3D);
		empty_joint->copy_settings_from(joint);

		joint_owner.replace(p_joint, empty_joint);
		memdelete(joint);
	}
}

void NorthstarPhysicsServer3D::joint_make_pin(RID p_joint, RID p_body_A, const Vector3 &p_local_A, RID p_body_B, const Vector3 &p_local_B) {
	NorthstarBody3D *body_A = body_owner.get_or_null(p_body_A);
	ERR_FAIL_NULL(body_A);

	if (!p_body_B.is_valid()) {
		ERR_FAIL_NULL(body_A->get_space());
		p_body_B = body_A->get_space()->get_static_global_body();
	}

	NorthstarBody3D *body_B = body_owner.get_or_null(p_body_B);
	ERR_FAIL_NULL(body_B);

	ERR_FAIL_COND(body_A == body_B);

	NorthstarJoint3D *prev_joint = joint_owner.get_or_null(p_joint);
	ERR_FAIL_NULL(prev_joint);

	NorthstarJoint3D *joint = memnew(NorthstarPinJoint3D(body_A, p_local_A, body_B, p_local_B));

	joint->copy_settings_from(prev_joint);
	joint_owner.replace(p_joint, joint);
	memdelete(prev_joint);
}

void NorthstarPhysicsServer3D::pin_joint_set_param(RID p_joint, PS3DE::PinJointParam p_param, real_t p_value) {
	NorthstarJoint3D *joint = joint_owner.get_or_null(p_joint);
	ERR_FAIL_NULL(joint);
	ERR_FAIL_COND(joint->get_type() != PS3DE::JOINT_TYPE_PIN);
	NorthstarPinJoint3D *pin_joint = static_cast<NorthstarPinJoint3D *>(joint);
	pin_joint->set_param(p_param, p_value);
}

real_t NorthstarPhysicsServer3D::pin_joint_get_param(RID p_joint, PS3DE::PinJointParam p_param) const {
	NorthstarJoint3D *joint = joint_owner.get_or_null(p_joint);
	ERR_FAIL_NULL_V(joint, 0);
	ERR_FAIL_COND_V(joint->get_type() != PS3DE::JOINT_TYPE_PIN, 0);
	NorthstarPinJoint3D *pin_joint = static_cast<NorthstarPinJoint3D *>(joint);
	return pin_joint->get_param(p_param);
}

void NorthstarPhysicsServer3D::pin_joint_set_local_a(RID p_joint, const Vector3 &p_A) {
	NorthstarJoint3D *joint = joint_owner.get_or_null(p_joint);
	ERR_FAIL_NULL(joint);
	ERR_FAIL_COND(joint->get_type() != PS3DE::JOINT_TYPE_PIN);
	NorthstarPinJoint3D *pin_joint = static_cast<NorthstarPinJoint3D *>(joint);
	pin_joint->set_pos_a(p_A);
}

Vector3 NorthstarPhysicsServer3D::pin_joint_get_local_a(RID p_joint) const {
	NorthstarJoint3D *joint = joint_owner.get_or_null(p_joint);
	ERR_FAIL_NULL_V(joint, Vector3());
	ERR_FAIL_COND_V(joint->get_type() != PS3DE::JOINT_TYPE_PIN, Vector3());
	NorthstarPinJoint3D *pin_joint = static_cast<NorthstarPinJoint3D *>(joint);
	return pin_joint->get_position_a();
}

void NorthstarPhysicsServer3D::pin_joint_set_local_b(RID p_joint, const Vector3 &p_B) {
	NorthstarJoint3D *joint = joint_owner.get_or_null(p_joint);
	ERR_FAIL_NULL(joint);
	ERR_FAIL_COND(joint->get_type() != PS3DE::JOINT_TYPE_PIN);
	NorthstarPinJoint3D *pin_joint = static_cast<NorthstarPinJoint3D *>(joint);
	pin_joint->set_pos_b(p_B);
}

Vector3 NorthstarPhysicsServer3D::pin_joint_get_local_b(RID p_joint) const {
	NorthstarJoint3D *joint = joint_owner.get_or_null(p_joint);
	ERR_FAIL_NULL_V(joint, Vector3());
	ERR_FAIL_COND_V(joint->get_type() != PS3DE::JOINT_TYPE_PIN, Vector3());
	NorthstarPinJoint3D *pin_joint = static_cast<NorthstarPinJoint3D *>(joint);
	return pin_joint->get_position_b();
}

void NorthstarPhysicsServer3D::joint_make_hinge(RID p_joint, RID p_body_A, const Transform3D &p_frame_A, RID p_body_B, const Transform3D &p_frame_B) {
	NorthstarBody3D *body_A = body_owner.get_or_null(p_body_A);
	ERR_FAIL_NULL(body_A);

	if (!p_body_B.is_valid()) {
		ERR_FAIL_NULL(body_A->get_space());
		p_body_B = body_A->get_space()->get_static_global_body();
	}

	NorthstarBody3D *body_B = body_owner.get_or_null(p_body_B);
	ERR_FAIL_NULL(body_B);

	ERR_FAIL_COND(body_A == body_B);

	NorthstarJoint3D *prev_joint = joint_owner.get_or_null(p_joint);
	ERR_FAIL_NULL(prev_joint);

	NorthstarJoint3D *joint = memnew(NorthstarHingeJoint3D(body_A, body_B, p_frame_A, p_frame_B));

	joint->copy_settings_from(prev_joint);
	joint_owner.replace(p_joint, joint);
	memdelete(prev_joint);
}

void NorthstarPhysicsServer3D::joint_make_hinge_simple(RID p_joint, RID p_body_A, const Vector3 &p_pivot_A, const Vector3 &p_axis_A, RID p_body_B, const Vector3 &p_pivot_B, const Vector3 &p_axis_B) {
	NorthstarBody3D *body_A = body_owner.get_or_null(p_body_A);
	ERR_FAIL_NULL(body_A);

	if (!p_body_B.is_valid()) {
		ERR_FAIL_NULL(body_A->get_space());
		p_body_B = body_A->get_space()->get_static_global_body();
	}

	NorthstarBody3D *body_B = body_owner.get_or_null(p_body_B);
	ERR_FAIL_NULL(body_B);

	ERR_FAIL_COND(body_A == body_B);

	NorthstarJoint3D *prev_joint = joint_owner.get_or_null(p_joint);
	ERR_FAIL_NULL(prev_joint);

	NorthstarJoint3D *joint = memnew(NorthstarHingeJoint3D(body_A, body_B, p_pivot_A, p_pivot_B, p_axis_A, p_axis_B));

	joint->copy_settings_from(prev_joint);
	joint_owner.replace(p_joint, joint);
	memdelete(prev_joint);
}

void NorthstarPhysicsServer3D::hinge_joint_set_param(RID p_joint, PS3DE::HingeJointParam p_param, real_t p_value) {
	NorthstarJoint3D *joint = joint_owner.get_or_null(p_joint);
	ERR_FAIL_NULL(joint);
	ERR_FAIL_COND(joint->get_type() != PS3DE::JOINT_TYPE_HINGE);
	NorthstarHingeJoint3D *hinge_joint = static_cast<NorthstarHingeJoint3D *>(joint);
	hinge_joint->set_param(p_param, p_value);
}

real_t NorthstarPhysicsServer3D::hinge_joint_get_param(RID p_joint, PS3DE::HingeJointParam p_param) const {
	NorthstarJoint3D *joint = joint_owner.get_or_null(p_joint);
	ERR_FAIL_NULL_V(joint, 0);
	ERR_FAIL_COND_V(joint->get_type() != PS3DE::JOINT_TYPE_HINGE, 0);
	NorthstarHingeJoint3D *hinge_joint = static_cast<NorthstarHingeJoint3D *>(joint);
	return hinge_joint->get_param(p_param);
}

void NorthstarPhysicsServer3D::hinge_joint_set_flag(RID p_joint, PS3DE::HingeJointFlag p_flag, bool p_enabled) {
	NorthstarJoint3D *joint = joint_owner.get_or_null(p_joint);
	ERR_FAIL_NULL(joint);
	ERR_FAIL_COND(joint->get_type() != PS3DE::JOINT_TYPE_HINGE);
	NorthstarHingeJoint3D *hinge_joint = static_cast<NorthstarHingeJoint3D *>(joint);
	hinge_joint->set_flag(p_flag, p_enabled);
}

bool NorthstarPhysicsServer3D::hinge_joint_get_flag(RID p_joint, PS3DE::HingeJointFlag p_flag) const {
	NorthstarJoint3D *joint = joint_owner.get_or_null(p_joint);
	ERR_FAIL_NULL_V(joint, false);
	ERR_FAIL_COND_V(joint->get_type() != PS3DE::JOINT_TYPE_HINGE, false);
	NorthstarHingeJoint3D *hinge_joint = static_cast<NorthstarHingeJoint3D *>(joint);
	return hinge_joint->get_flag(p_flag);
}

void NorthstarPhysicsServer3D::joint_set_solver_priority(RID p_joint, int p_priority) {
	NorthstarJoint3D *joint = joint_owner.get_or_null(p_joint);
	ERR_FAIL_NULL(joint);
	joint->set_priority(p_priority);
}

int NorthstarPhysicsServer3D::joint_get_solver_priority(RID p_joint) const {
	NorthstarJoint3D *joint = joint_owner.get_or_null(p_joint);
	ERR_FAIL_NULL_V(joint, 0);
	return joint->get_priority();
}

void NorthstarPhysicsServer3D::joint_disable_collisions_between_bodies(RID p_joint, bool p_disable) {
	NorthstarJoint3D *joint = joint_owner.get_or_null(p_joint);
	ERR_FAIL_NULL(joint);

	joint->disable_collisions_between_bodies(p_disable);

	if (2 == joint->get_body_count()) {
		NorthstarBody3D *body_a = *joint->get_body_ptr();
		NorthstarBody3D *body_b = *(joint->get_body_ptr() + 1);

		if (p_disable) {
			body_add_collision_exception(body_a->get_self(), body_b->get_self());
			body_add_collision_exception(body_b->get_self(), body_a->get_self());
		} else {
			body_remove_collision_exception(body_a->get_self(), body_b->get_self());
			body_remove_collision_exception(body_b->get_self(), body_a->get_self());
		}
	}
}

bool NorthstarPhysicsServer3D::joint_is_disabled_collisions_between_bodies(RID p_joint) const {
	NorthstarJoint3D *joint = joint_owner.get_or_null(p_joint);
	ERR_FAIL_NULL_V(joint, true);

	return joint->is_disabled_collisions_between_bodies();
}

PS3DE::JointType NorthstarPhysicsServer3D::joint_get_type(RID p_joint) const {
	NorthstarJoint3D *joint = joint_owner.get_or_null(p_joint);
	ERR_FAIL_NULL_V(joint, PS3DE::JOINT_TYPE_PIN);
	return joint->get_type();
}

void NorthstarPhysicsServer3D::joint_make_slider(RID p_joint, RID p_body_A, const Transform3D &p_local_frame_A, RID p_body_B, const Transform3D &p_local_frame_B) {
	NorthstarBody3D *body_A = body_owner.get_or_null(p_body_A);
	ERR_FAIL_NULL(body_A);

	if (!p_body_B.is_valid()) {
		ERR_FAIL_NULL(body_A->get_space());
		p_body_B = body_A->get_space()->get_static_global_body();
	}

	NorthstarBody3D *body_B = body_owner.get_or_null(p_body_B);
	ERR_FAIL_NULL(body_B);

	ERR_FAIL_COND(body_A == body_B);

	NorthstarJoint3D *prev_joint = joint_owner.get_or_null(p_joint);
	ERR_FAIL_NULL(prev_joint);

	NorthstarJoint3D *joint = memnew(NorthstarSliderJoint3D(body_A, body_B, p_local_frame_A, p_local_frame_B));

	joint->copy_settings_from(prev_joint);
	joint_owner.replace(p_joint, joint);
	memdelete(prev_joint);
}

void NorthstarPhysicsServer3D::slider_joint_set_param(RID p_joint, PS3DE::SliderJointParam p_param, real_t p_value) {
	NorthstarJoint3D *joint = joint_owner.get_or_null(p_joint);
	ERR_FAIL_NULL(joint);
	ERR_FAIL_COND(joint->get_type() != PS3DE::JOINT_TYPE_SLIDER);
	NorthstarSliderJoint3D *slider_joint = static_cast<NorthstarSliderJoint3D *>(joint);
	slider_joint->set_param(p_param, p_value);
}

real_t NorthstarPhysicsServer3D::slider_joint_get_param(RID p_joint, PS3DE::SliderJointParam p_param) const {
	NorthstarJoint3D *joint = joint_owner.get_or_null(p_joint);
	ERR_FAIL_NULL_V(joint, 0);
	ERR_FAIL_COND_V(joint->get_type() != PS3DE::JOINT_TYPE_SLIDER, 0);
	NorthstarSliderJoint3D *slider_joint = static_cast<NorthstarSliderJoint3D *>(joint);
	return slider_joint->get_param(p_param);
}

void NorthstarPhysicsServer3D::joint_make_cone_twist(RID p_joint, RID p_body_A, const Transform3D &p_local_frame_A, RID p_body_B, const Transform3D &p_local_frame_B) {
	NorthstarBody3D *body_A = body_owner.get_or_null(p_body_A);
	ERR_FAIL_NULL(body_A);

	if (!p_body_B.is_valid()) {
		ERR_FAIL_NULL(body_A->get_space());
		p_body_B = body_A->get_space()->get_static_global_body();
	}

	NorthstarBody3D *body_B = body_owner.get_or_null(p_body_B);
	ERR_FAIL_NULL(body_B);

	ERR_FAIL_COND(body_A == body_B);

	NorthstarJoint3D *prev_joint = joint_owner.get_or_null(p_joint);
	ERR_FAIL_NULL(prev_joint);

	NorthstarJoint3D *joint = memnew(NorthstarConeTwistJoint3D(body_A, body_B, p_local_frame_A, p_local_frame_B));

	joint->copy_settings_from(prev_joint);
	joint_owner.replace(p_joint, joint);
	memdelete(prev_joint);
}

void NorthstarPhysicsServer3D::cone_twist_joint_set_param(RID p_joint, PS3DE::ConeTwistJointParam p_param, real_t p_value) {
	NorthstarJoint3D *joint = joint_owner.get_or_null(p_joint);
	ERR_FAIL_NULL(joint);
	ERR_FAIL_COND(joint->get_type() != PS3DE::JOINT_TYPE_CONE_TWIST);
	NorthstarConeTwistJoint3D *cone_twist_joint = static_cast<NorthstarConeTwistJoint3D *>(joint);
	cone_twist_joint->set_param(p_param, p_value);
}

real_t NorthstarPhysicsServer3D::cone_twist_joint_get_param(RID p_joint, PS3DE::ConeTwistJointParam p_param) const {
	NorthstarJoint3D *joint = joint_owner.get_or_null(p_joint);
	ERR_FAIL_NULL_V(joint, 0);
	ERR_FAIL_COND_V(joint->get_type() != PS3DE::JOINT_TYPE_CONE_TWIST, 0);
	NorthstarConeTwistJoint3D *cone_twist_joint = static_cast<NorthstarConeTwistJoint3D *>(joint);
	return cone_twist_joint->get_param(p_param);
}

void NorthstarPhysicsServer3D::joint_make_generic_6dof(RID p_joint, RID p_body_A, const Transform3D &p_local_frame_A, RID p_body_B, const Transform3D &p_local_frame_B) {
	NorthstarBody3D *body_A = body_owner.get_or_null(p_body_A);
	ERR_FAIL_NULL(body_A);

	if (!p_body_B.is_valid()) {
		ERR_FAIL_NULL(body_A->get_space());
		p_body_B = body_A->get_space()->get_static_global_body();
	}

	NorthstarBody3D *body_B = body_owner.get_or_null(p_body_B);
	ERR_FAIL_NULL(body_B);

	ERR_FAIL_COND(body_A == body_B);

	NorthstarJoint3D *prev_joint = joint_owner.get_or_null(p_joint);
	ERR_FAIL_NULL(prev_joint);

	NorthstarJoint3D *joint = memnew(NorthstarGeneric6DOFJoint3D(body_A, body_B, p_local_frame_A, p_local_frame_B, true));

	joint->copy_settings_from(prev_joint);
	joint_owner.replace(p_joint, joint);
	memdelete(prev_joint);
}

void NorthstarPhysicsServer3D::generic_6dof_joint_set_param(RID p_joint, Vector3::Axis p_axis, PS3DE::G6DOFJointAxisParam p_param, real_t p_value) {
	NorthstarJoint3D *joint = joint_owner.get_or_null(p_joint);
	ERR_FAIL_NULL(joint);
	ERR_FAIL_COND(joint->get_type() != PS3DE::JOINT_TYPE_6DOF);
	NorthstarGeneric6DOFJoint3D *generic_6dof_joint = static_cast<NorthstarGeneric6DOFJoint3D *>(joint);
	generic_6dof_joint->set_param(p_axis, p_param, p_value);
}

real_t NorthstarPhysicsServer3D::generic_6dof_joint_get_param(RID p_joint, Vector3::Axis p_axis, PS3DE::G6DOFJointAxisParam p_param) const {
	NorthstarJoint3D *joint = joint_owner.get_or_null(p_joint);
	ERR_FAIL_NULL_V(joint, 0);
	ERR_FAIL_COND_V(joint->get_type() != PS3DE::JOINT_TYPE_6DOF, 0);
	NorthstarGeneric6DOFJoint3D *generic_6dof_joint = static_cast<NorthstarGeneric6DOFJoint3D *>(joint);
	return generic_6dof_joint->get_param(p_axis, p_param);
}

void NorthstarPhysicsServer3D::generic_6dof_joint_set_flag(RID p_joint, Vector3::Axis p_axis, PS3DE::G6DOFJointAxisFlag p_flag, bool p_enable) {
	NorthstarJoint3D *joint = joint_owner.get_or_null(p_joint);
	ERR_FAIL_NULL(joint);
	ERR_FAIL_COND(joint->get_type() != PS3DE::JOINT_TYPE_6DOF);
	NorthstarGeneric6DOFJoint3D *generic_6dof_joint = static_cast<NorthstarGeneric6DOFJoint3D *>(joint);
	generic_6dof_joint->set_flag(p_axis, p_flag, p_enable);
}

bool NorthstarPhysicsServer3D::generic_6dof_joint_get_flag(RID p_joint, Vector3::Axis p_axis, PS3DE::G6DOFJointAxisFlag p_flag) const {
	NorthstarJoint3D *joint = joint_owner.get_or_null(p_joint);
	ERR_FAIL_NULL_V(joint, false);
	ERR_FAIL_COND_V(joint->get_type() != PS3DE::JOINT_TYPE_6DOF, false);
	NorthstarGeneric6DOFJoint3D *generic_6dof_joint = static_cast<NorthstarGeneric6DOFJoint3D *>(joint);
	return generic_6dof_joint->get_flag(p_axis, p_flag);
}

void NorthstarPhysicsServer3D::generic_6dof_joint_set_angular_target_rotation(RID p_joint, const Quaternion &p_target_rotation) {
	ERR_FAIL_COND_MSG(!p_target_rotation.is_finite() || p_target_rotation.length_squared() <= CMP_EPSILON, "Angular target rotation must be a finite, non-zero quaternion.");

	NorthstarJoint3D *joint = joint_owner.get_or_null(p_joint);
	ERR_FAIL_NULL(joint);
	ERR_FAIL_COND(joint->get_type() != PS3DE::JOINT_TYPE_6DOF);
	WARN_PRINT_ONCE("Quaternion angular target rotations for Generic6DOFJoint3D are only supported by Jolt Physics. This value will be ignored by NorthstarPhysics3D.");
}

Quaternion NorthstarPhysicsServer3D::generic_6dof_joint_get_angular_target_rotation(RID p_joint) const {
	const NorthstarJoint3D *joint = joint_owner.get_or_null(p_joint);
	ERR_FAIL_NULL_V(joint, Quaternion());
	ERR_FAIL_COND_V(joint->get_type() != PS3DE::JOINT_TYPE_6DOF, Quaternion());

	// NorthstarPhysics3D does not apply angular spring equilibrium points, so there is no body-space target to return.
	WARN_PRINT_ONCE("Quaternion angular target rotations for Generic6DOFJoint3D are only supported by Jolt Physics. NorthstarPhysics3D returns the identity quaternion.");
	return Quaternion();
}

void NorthstarPhysicsServer3D::free_rid(RID p_rid) {
	_update_shapes(); //just in case

	if (shape_owner.owns(p_rid)) {
		NorthstarShape3D *shape = shape_owner.get_or_null(p_rid);

		while (shape->get_owners().size()) {
			NorthstarShapeOwner3D *so = shape->get_owners().begin()->key;
			so->remove_shape(shape);
		}

		shape_owner.free(p_rid);
		memdelete(shape);
	} else if (body_owner.owns(p_rid)) {
		NorthstarBody3D *body = body_owner.get_or_null(p_rid);

		body->set_space(nullptr);

		while (body->get_shape_count()) {
			body->remove_shape(0);
		}

		body_owner.free(p_rid);
		memdelete(body);
	} else if (soft_body_owner.owns(p_rid)) {
		NorthstarSoftBody3D *soft_body = soft_body_owner.get_or_null(p_rid);

		soft_body->set_space(nullptr);

		soft_body_owner.free(p_rid);
		memdelete(soft_body);
	} else if (area_owner.owns(p_rid)) {
		NorthstarArea3D *area = area_owner.get_or_null(p_rid);

		area->set_space(nullptr);

		while (area->get_shape_count()) {
			area->remove_shape(0);
		}

		area_owner.free(p_rid);
		memdelete(area);
	} else if (space_owner.owns(p_rid)) {
		NorthstarSpace3D *space = space_owner.get_or_null(p_rid);

		while (space->get_objects().size()) {
			NorthstarCollisionObject3D *co = static_cast<NorthstarCollisionObject3D *>(*space->get_objects().begin());
			co->set_space(nullptr);
		}

		active_spaces.erase(space);
		free_rid(space->get_default_area()->get_self());
		free_rid(space->get_static_global_body());

		space_owner.free(p_rid);
		memdelete(space);
	} else if (joint_owner.owns(p_rid)) {
		NorthstarJoint3D *joint = joint_owner.get_or_null(p_rid);

		joint_owner.free(p_rid);
		memdelete(joint);

	} else {
		ERR_FAIL_MSG("Invalid ID.");
	}
}

void NorthstarPhysicsServer3D::set_active(bool p_active) {
	active = p_active;
}

void NorthstarPhysicsServer3D::init() {
	stepper = memnew(NorthstarStep3D);
}

void NorthstarPhysicsServer3D::step(real_t p_step) {
	if (!active) {
		return;
	}

	_update_shapes();

	island_count = 0;
	active_objects = 0;
	collision_pairs = 0;
	for (NorthstarSpace3D *E : active_spaces) {
		stepper->step(E, p_step);
		island_count += E->get_island_count();
		active_objects += E->get_active_objects();
		collision_pairs += E->get_collision_pairs();
	}
}

void NorthstarPhysicsServer3D::sync() {
	doing_sync = true;
}

void NorthstarPhysicsServer3D::flush_queries() {
	if (!active) {
		return;
	}

	flushing_queries = true;

	uint64_t time_beg = OS::get_singleton()->get_ticks_usec();

	for (NorthstarSpace3D *E : active_spaces) {
		NorthstarSpace3D *space = E;
		space->call_queries();
	}

	flushing_queries = false;

	if (EngineDebugger::is_profiling("servers")) {
		uint64_t total_time[NorthstarSpace3D::ELAPSED_TIME_MAX];
		static const char *time_name[NorthstarSpace3D::ELAPSED_TIME_MAX] = {
			"integrate_forces",
			"generate_islands",
			"setup_constraints",
			"solve_constraints",
			"integrate_velocities"
		};

		for (int i = 0; i < NorthstarSpace3D::ELAPSED_TIME_MAX; i++) {
			total_time[i] = 0;
		}

		for (const NorthstarSpace3D *E : active_spaces) {
			for (int i = 0; i < NorthstarSpace3D::ELAPSED_TIME_MAX; i++) {
				total_time[i] += E->get_elapsed_time(NorthstarSpace3D::ElapsedTime(i));
			}
		}

		Array values;
		values.resize(NorthstarSpace3D::ELAPSED_TIME_MAX * 2);
		for (int i = 0; i < NorthstarSpace3D::ELAPSED_TIME_MAX; i++) {
			values[i * 2 + 0] = time_name[i];
			values[i * 2 + 1] = USEC_TO_SEC(total_time[i]);
		}
		values.push_back("flush_queries");
		values.push_back(USEC_TO_SEC(OS::get_singleton()->get_ticks_usec() - time_beg));

		values.push_front("physics_3d");
		EngineDebugger::profiler_add_frame_data("servers", values);
	}
}

void NorthstarPhysicsServer3D::end_sync() {
	doing_sync = false;
}

void NorthstarPhysicsServer3D::finish() {
	memdelete(stepper);
}

int NorthstarPhysicsServer3D::get_process_info(PS3DE::ProcessInfo p_info) {
	switch (p_info) {
		case PS3DE::INFO_ACTIVE_OBJECTS: {
			return active_objects;
		} break;
		case PS3DE::INFO_COLLISION_PAIRS: {
			return collision_pairs;
		} break;
		case PS3DE::INFO_ISLAND_COUNT: {
			return island_count;
		} break;
	}

	return 0;
}

void NorthstarPhysicsServer3D::_update_shapes() {
	while (pending_shape_update_list.first()) {
		pending_shape_update_list.first()->self()->_shape_changed();
		pending_shape_update_list.remove(pending_shape_update_list.first());
	}
}

void NorthstarPhysicsServer3D::_shape_col_cbk(const Vector3 &p_point_A, int p_index_A, const Vector3 &p_point_B, int p_index_B, const Vector3 &normal, void *p_userdata) {
	CollCbkData *cbk = static_cast<CollCbkData *>(p_userdata);

	if (cbk->max == 0) {
		return;
	}

	if (cbk->amount == cbk->max) {
		//find least deep
		real_t min_depth = 1e20;
		int min_depth_idx = 0;
		for (int i = 0; i < cbk->amount; i++) {
			real_t d = cbk->ptr[i * 2 + 0].distance_squared_to(cbk->ptr[i * 2 + 1]);
			if (d < min_depth) {
				min_depth = d;
				min_depth_idx = i;
			}
		}

		real_t d = p_point_A.distance_squared_to(p_point_B);
		if (d < min_depth) {
			return;
		}
		cbk->ptr[min_depth_idx * 2 + 0] = p_point_A;
		cbk->ptr[min_depth_idx * 2 + 1] = p_point_B;

	} else {
		cbk->ptr[cbk->amount * 2 + 0] = p_point_A;
		cbk->ptr[cbk->amount * 2 + 1] = p_point_B;
		cbk->amount++;
	}
}

NorthstarPhysicsServer3D *NorthstarPhysicsServer3D::northstar_singleton = nullptr;
NorthstarPhysicsServer3D::NorthstarPhysicsServer3D(bool p_using_threads) {
	northstar_singleton = this;
	NorthstarBroadPhase3D::create_func = NorthstarBroadPhase3DBVH::_create;

	using_threads = p_using_threads;
}
