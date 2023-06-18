#include "globalStuff.h"

#include "cLightManager.h"
#include "cFlyCamera.h"

#include "cMeshObject.h"
#include <string>

extern cLightManager* g_pTheLights;// = NULL;

extern bool g_bShowDebugLightSpheres;// = true;

unsigned int g_SelectedLightIndex = 0;

// Defined in theMain.cpp
cMeshObject* pFindObjectByFriendlyName(std::string theName);

extern cFlyCamera* g_pFlyCamera;

bool g_MouseLeftButtonDown = false;
float g_MouseLastWheelPosition = 0.0f;
bool g_InitialMousePositionSampled = false;
glm::vec2 g_MouseLastPosition = glm::vec2(0.0f, 0.0f);

// Called when the mouse moves over the window
// Can also get this with:
//        double xpos, ypos;
//        glfwGetCursorPos(window, &xpos, &ypos);
void cursor_position_callback(GLFWwindow* window, double xpos, double ypos)
{
    // The mouse positions aren't zero at start up, 
    //  so wait until the 1st callback to set the initial values
    if ( ! ::g_InitialMousePositionSampled )
    {
        ::g_MouseLastPosition.x = (float)xpos;
        ::g_MouseLastPosition.y = (float)ypos;
        ::g_InitialMousePositionSampled = true;
    }

    if ( ::g_MouseLeftButtonDown )
    {
        float deltaX = (float)xpos - ::g_MouseLastPosition.x;
        float deltaY = (float)ypos - ::g_MouseLastPosition.y;

        if (deltaX > 0.0f)
        {
            ::g_pFlyCamera->RotateOrYawLeft(deltaX);
        }
        if (deltaX < 0.0f)
        {
            ::g_pFlyCamera->RotateOrYawRight(-deltaX);
        }

        if (deltaY > 0.0f)
        {
            ::g_pFlyCamera->PitchUp(deltaY);
        }
        if (deltaY < 0.0f)
        {
            ::g_pFlyCamera->PitchDown(-deltaY);
        }
    }//if ( ::g_MouseLeftButtonDown )

    ::g_MouseLastPosition.x = xpos;
    ::g_MouseLastPosition.y = ypos;

    return;
}

// Called when the mouse buttons are pressed (or relased) over the window
// Can also get this with:
//        int state = glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT);
//        if (state == GLFW_PRESS)
void mouse_button_callback(GLFWwindow* window, int button, int action, int mods)
{

    if (button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_PRESS)
    {
        ::g_MouseLeftButtonDown = true;
    }
    if (button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_RELEASE)
    {
        ::g_MouseLeftButtonDown = false;
    }

    return;
}

void scroll_callback(GLFWwindow* window, double xoffset, double yoffset)
{
    float movementSpeed = ::g_pFlyCamera->getMovementSpeed();

    const float MOUSE_WHEEL_CHANGE_SENSITIVITY = 0.1f;

    movementSpeed += ((float)yoffset * MOUSE_WHEEL_CHANGE_SENSITIVITY);

    if ( movementSpeed < 0.0f )
    {
        movementSpeed = 0.0f;
    }

    ::g_pFlyCamera->setMovementSpeed(movementSpeed);

    return;
}

//    void function_name(GLFWwindow* window, int key, int scancode, int action, int mods)
void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods)
{
    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS)
    {
        glfwSetWindowShouldClose(window, GLFW_TRUE);
    }

    // Turns off and on the "debug spheres"
    if (key == GLFW_KEY_0 && action == GLFW_PRESS)
    {
        ::g_bShowDebugLightSpheres = !::g_bShowDebugLightSpheres;
    }

    // Is the shift and ONLY the shift down?
    if ((mods & GLFW_MOD_SHIFT) == GLFW_MOD_SHIFT)
    {
        if ((key == GLFW_KEY_7) && (action == GLFW_PRESS))
        {
            ::g_SelectedLightIndex++;
            // Too large? 
            if (::g_SelectedLightIndex == cLightManager::NUMBEROFLIGHTS)
            {
                ::g_SelectedLightIndex = 0;
            }
        }

        if ((key == GLFW_KEY_6) && (action == GLFW_PRESS))
        {
            if (::g_SelectedLightIndex == 0)
            {
                ::g_SelectedLightIndex = cLightManager::NUMBEROFLIGHTS - 1;
            }
            else
            {
                ::g_SelectedLightIndex--;
            }
        }

    }// if ((mods & GLFW_MOD_SHIFT) == GLFW_MOD_SHIFT)


    const float CAMERA_MOVE_SPEED = 0.1f;

    if (mods == GLFW_MOD_SHIFT)
    {
        // Shift ONLY is down
    }


    if ((mods & GLFW_MOD_SHIFT) == GLFW_MOD_SHIFT)
    {
        // Shift is down and maybe other keys as well
    }

}

bool isShiftDown(GLFWwindow* window)
{
    if (glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS)
    {
        return true;
    }

    if (glfwGetKey(window, GLFW_KEY_RIGHT_SHIFT) == GLFW_PRESS)
    {
        return true;
    }
    return false;
}

bool isControlDown(GLFWwindow* window)
{
    if (glfwGetKey(window, GLFW_KEY_RIGHT_CONTROL) == GLFW_PRESS)
    {
        return true;
    }

    if (glfwGetKey(window, GLFW_KEY_LEFT_CONTROL) == GLFW_PRESS)
    {
        return true;
    }
    return false;
}

void handleKeyboardInput(GLFWwindow* window)
{
    const float CAMERA_MOVE_SPEED = 0.5f;
    const float LIGHT_MOVE_SPEED = 0.05f;

    if (isShiftDown(window))
    {
        // I'll be messing with the lights...
        if (glfwGetKey(window, GLFW_KEY_A))
        {
            // Move "left"
            ::g_pTheLights->myLights[g_SelectedLightIndex].position.x += CAMERA_MOVE_SPEED;
        }

        if (glfwGetKey(window, GLFW_KEY_D))
        {
            // Move "right"
            ::g_pTheLights->myLights[g_SelectedLightIndex].position.x -= CAMERA_MOVE_SPEED;
        }

        if (glfwGetKey(window, GLFW_KEY_W))
        {
            // Move "forward"
            ::g_pTheLights->myLights[g_SelectedLightIndex].position.z += CAMERA_MOVE_SPEED;
        }
        if (glfwGetKey(window, GLFW_KEY_S))
        {
            // Move "backwards"
            ::g_pTheLights->myLights[g_SelectedLightIndex].position.z -= CAMERA_MOVE_SPEED;
        }

        if (glfwGetKey(window, GLFW_KEY_Q))
        {
            // Move "down"
            ::g_pTheLights->myLights[g_SelectedLightIndex].position.y -= CAMERA_MOVE_SPEED;
        }
        if (glfwGetKey(window, GLFW_KEY_E))
        {
            // Move "up"
            ::g_pTheLights->myLights[g_SelectedLightIndex].position.y += CAMERA_MOVE_SPEED;
        }

        const float LINEAR_ATTEN_CHANGE_PERCENT = 0.01f;

        if (glfwGetKey(window, GLFW_KEY_1))
        {
            ::g_pTheLights->myLights[g_SelectedLightIndex].atten.y *= (1.0f + LINEAR_ATTEN_CHANGE_PERCENT);
        }
        if (glfwGetKey(window, GLFW_KEY_2))
        {
            ::g_pTheLights->myLights[g_SelectedLightIndex].atten.y *= (1.0f - LINEAR_ATTEN_CHANGE_PERCENT);
        }

        if (glfwGetKey(window, GLFW_KEY_3))
        {
            ::g_pTheLights->myLights[g_SelectedLightIndex].atten.z *= (1.0f + LINEAR_ATTEN_CHANGE_PERCENT);
        }
        if (glfwGetKey(window, GLFW_KEY_4))
        {
            ::g_pTheLights->myLights[g_SelectedLightIndex].atten.z *= (1.0f - LINEAR_ATTEN_CHANGE_PERCENT);
        }

        if (glfwGetKey(window, GLFW_KEY_5))
        {
            //            ::g_pTheLights->myLights[g_SelectedLightIndex].param2.x = 1.0f;
            ::g_pTheLights->myLights[g_SelectedLightIndex].TurnOn();
        }
        if (glfwGetKey(window, GLFW_KEY_6))
        {
            ::g_pTheLights->myLights[g_SelectedLightIndex].TurnOff();
            //            ::g_pTheLights->myLights[g_SelectedLightIndex].param2.x = 0.0f;
        }

    }
    else if (glfwGetKey(window, GLFW_KEY_7) ) // Do Object stuff
    {
        g_cameraEye = glm::vec3(-45.6, 4.0, -4.0f);
         g_cameraTarget = glm::vec3(0.0f, 0.0f, 0.0f);

    }
    else if (glfwGetKey(window, GLFW_KEY_1)) {
        g_cameraEye = glm::vec3(26.6, 1.0, 1.0f);
        g_cameraTarget = glm::vec3(0.0f, 0.0f, 0.0f);
    }
    else if (glfwGetKey(window, GLFW_KEY_2)) {
        g_cameraEye = glm::vec3(147.6, 80.0, 82.5f);
        g_cameraTarget = glm::vec3(0.0f, 0.0f, 0.0f);
    }
    else if (glfwGetKey(window, GLFW_KEY_3)) {
        g_cameraEye = glm::vec3(-15.4f, -1.0f, 18.0f);
        g_cameraTarget = glm::vec3(-46.0f, 7.5f, 12.5f);
    }
    else if (glfwGetKey(window, GLFW_KEY_4)) {
        g_cameraEye = glm::vec3(-53.9f, -0.5f, 15.0f);
        g_cameraTarget = glm::vec3(-10.0f, 10.5f, 6.5f);
    }
    else if (glfwGetKey(window, GLFW_KEY_5)) {
        g_cameraEye = glm::vec3(-51.9f, -0.5f, 15.0f);
        g_cameraTarget = glm::vec3(-133.5, 22.0f, -59.0f);
    }else if (glfwGetKey(window, GLFW_KEY_6))
    {
        g_cameraEye = glm::vec3(-32.5f, 7.5f, 5.5f);
        g_cameraTarget = glm::vec3(0.0f, 10.0f, 0.0f);
    }
    else {
        // Do camera stuff
        if (glfwGetKey(window, GLFW_KEY_A))
        {
            // Move "left"
            ::g_cameraEye.x += CAMERA_MOVE_SPEED;
        }

        if (glfwGetKey(window, GLFW_KEY_D))
        {
            // Move "right"
            ::g_cameraEye.x -= CAMERA_MOVE_SPEED;
        }

        if (glfwGetKey(window, GLFW_KEY_W))
        {
            // Move "forward"
            ::g_cameraEye.z += CAMERA_MOVE_SPEED;
        }
        if (glfwGetKey(window, GLFW_KEY_S))
        {
            // Move "backwards"
            ::g_cameraEye.z -= CAMERA_MOVE_SPEED;
        }

        if (glfwGetKey(window, GLFW_KEY_Q))
        {
            // Move "down"
            ::g_cameraEye.y -= CAMERA_MOVE_SPEED;
        }
        if (glfwGetKey(window, GLFW_KEY_E))
        {
            // Move "up"
            ::g_cameraEye.y += CAMERA_MOVE_SPEED;
        }
    }


    return;
}
