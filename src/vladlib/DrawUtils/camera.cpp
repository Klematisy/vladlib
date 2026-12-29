#include "camera.h"

#include "vladlib/environment.h"
#include "glm/glm.hpp"
#include "glm/gtc/matrix_transform.hpp"

VLADLIB_NAMESPACE_USING;

glm::mat4 Camera::CalculateView() const {
    glm::mat4 view(1.0f);

    view = glm::rotate(view, glm::radians(transform.rotation.x), glm::vec3(1.0f, 0.0f, 0.0f));
    view = glm::rotate(view, glm::radians(transform.rotation.y), glm::vec3(0.0f, 1.0f, 0.0f));
    view = glm::rotate(view, glm::radians(transform.rotation.z), glm::vec3(0.0f, 0.0f, 1.0f));
    view = glm::translate(view, -transform.position);

    return view;
}

glm::mat4 Camera::CalculateVP() const { return CalculateView(); }
glm::mat4 Camera::CalculateProject() const { return glm::mat4(1.0f); }

PerspectiveCamera::PerspectiveCamera()
    : Camera()
{
    zNear = 0.01f;
    zFar = 1.f;
}

glm::mat4 PerspectiveCamera::CalculateVP() const {
    return glm::perspective<float>(glm::radians(fov), aspectRatio, zNear, zFar) * CalculateView();
}

glm::mat4 PerspectiveCamera::CalculateProject() const {
    return glm::perspective(glm::radians(fov), aspectRatio, zNear, zFar);
}



OrthographicCamera::OrthographicCamera()
    : Camera()
{
    zNear = -1.f;
    zFar = 1.f;
}

glm::mat4 OrthographicCamera::CalculateVP() const {
    return glm::ortho(left, right, bottom, top, zNear, zFar) * CalculateView();
}

glm::mat4 OrthographicCamera::CalculateProject() const {
    return glm::ortho(left, right, bottom, top, zNear, zFar);
}
