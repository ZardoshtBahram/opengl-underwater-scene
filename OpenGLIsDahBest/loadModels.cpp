#include "globalStuff.h"

#include <vector>
#include <string>
#include "cVAOManager/cVAOManager.h"
#include "cMeshObject.h"
#include <iostream>

extern cMeshObject* g_pSkySphere;// = NULL;  



void objectLoader(std::vector< cMeshObject* >& vec_pMeshesToDraw, cMeshObject* object, std::string meshName, glm::vec3 colour, glm::vec3 position, glm::vec3 orientation,
    float scale, std::string friendlyName, bool isWire = false, bool bDontLight = false) {
    object->meshName = meshName;
    object->orientation = orientation;
    object->diffuseColour = colour;
    object->specularColourRGB = colour;
    object->position = position;
    object->scale = scale;
    object->friendlyName = friendlyName;
    object->isWireframe = isWire;
    object->bDontLight = bDontLight;
  
    vec_pMeshesToDraw.push_back(object);
}


// Returns true if there were no errors.
// If there are errors, vecErrors has error detail text.
bool LoadModels(cVAOManager* pModelManger, GLuint shaderProgram,
                std::vector< cMeshObject* > &vec_pMeshesToDraw,
                std::vector<std::string> &vecErrors, 
                bool bLogProgressToConsole /*=true*/)
{
    bool bAnyErrors = false;

    std::vector<std::string> vecModelsToLoad;


    vecModelsToLoad.push_back("assets/models/inverted_Ocean_xyz_n.ply");
    vecModelsToLoad.push_back("assets/models/Ocean_xyz_n.ply");
    vecModelsToLoad.push_back("assets/models/Smooth_UV_Sphere_xyz_n.ply");
    vecModelsToLoad.push_back("assets/models/Seafloor_xyz_n.ply");
    vecModelsToLoad.push_back("assets/models/Shipwreck_xyz_n.ply");
    vecModelsToLoad.push_back("assets/models/BlueWhale_xyz_n.ply");
    vecModelsToLoad.push_back("assets/models/shark.ply");
    vecModelsToLoad.push_back("assets/models/fish.ply");
    vecModelsToLoad.push_back("assets/models/Jellyfish_xyz.ply");
    vecModelsToLoad.push_back("assets/models/fishcluster_xyz.ply");
    vecModelsToLoad.push_back("assets/models/TropicalFish01_1_xyz.ply");
    vecModelsToLoad.push_back("assets/models/Santa Octopus.ply");
    vecModelsToLoad.push_back("assets/models/PacificCod_xyz.ply");
    vecModelsToLoad.push_back("assets/models/SM_Env_Rock_01.ply");
    vecModelsToLoad.push_back("assets/models/SM_Env_Rock_02.ply");
    vecModelsToLoad.push_back("assets/models/SM_Env_Rock_03.ply");
    vecModelsToLoad.push_back("assets/models/Rock_Arch_01.ply");
    vecModelsToLoad.push_back("assets/models/Rock_Skull_01.ply");

    //Plants
    vecModelsToLoad.push_back("assets/models/Grass_01.ply");
    vecModelsToLoad.push_back("assets/models/Grass_02.ply");
    vecModelsToLoad.push_back("assets/models/Plants_02.ply");
    vecModelsToLoad.push_back("assets/models/Plants_03.ply");
    vecModelsToLoad.push_back("assets/models/plant.ply");
    vecModelsToLoad.push_back("assets/models/seaweed.ply");

    //debris
    vecModelsToLoad.push_back("assets/models/Bottle.ply");
    vecModelsToLoad.push_back("assets/models/Skull.ply");
    vecModelsToLoad.push_back("assets/models/Anchor.ply");
    vecModelsToLoad.push_back("assets/models/Barrel.ply");
    vecModelsToLoad.push_back("assets/models/Cannon.ply");
    vecModelsToLoad.push_back("assets/models/Debris.ply");
    vecModelsToLoad.push_back("assets/models/Debris_02.ply");
    vecModelsToLoad.push_back("assets/models/Debris_03.ply");
    vecModelsToLoad.push_back("assets/models/Fishing_Crate_01.ply");
    vecModelsToLoad.push_back("assets/models/Stack_05.ply");


    vecModelsToLoad.push_back("assets/models/Imposter_Shapes/Quad_2_sided_aligned_on_XY_plane.ply");
    vecModelsToLoad.push_back("assets/models/Imposter_Shapes/Textured_Cube.ply");
    // this is our "skybox" model
    vecModelsToLoad.push_back("assets/models/Isoshphere_smooth_inverted_normals_xyz_n_uv.ply");

    vecModelsToLoad.push_back("assets/models/Big_Flat_Mesh_xyz_n_uv.ply");

    for ( std::string modelName : vecModelsToLoad )
    {
        sModelDrawInfo modelILoadedInfo;
        if ( pModelManger->LoadModelIntoVAO(modelName, modelILoadedInfo, shaderProgram) )
        {
            if (bLogProgressToConsole)
            {
                std::cout
                    << "Loaded <" << modelName << "> OK: "
                    << modelILoadedInfo.numberOfTriangles << " triangles, "
                    << modelILoadedInfo.numberOfVertices << " vertices." << std::endl;
            }
        }
        else
        {
            // Error
            bAnyErrors = true;

            vecErrors.push_back("Error: Didn't load >" + modelName + "<");

            if (bLogProgressToConsole)
            {
                std::cout << "Error: Didn't load >" << modelName << "<" << std::endl;
            }
        }//if ( pModelManger->LoadModelIntoVAO(...

    }//for ...vecModelsToLoad


    //  // "Imposter" flat quad
    //cMeshObject* p2DImposterQuad = new cMeshObject();
    //p2DImposterQuad->meshName = "assets/models/Imposter_Shapes/Quad_2_sided_aligned_on_XY_plane.ply";
    ////    p2DImposterQuad->meshName = "assets/models/Imposter_Shapes/Textured_Cube.ply";
    //p2DImposterQuad->diffuseColour = glm::vec3(0.0f, 0.0f, 0.0f);
    //p2DImposterQuad->specularColourRGB = glm::vec3(1.0f, 1.0f, 1.0f);
    //p2DImposterQuad->specularPower_or_shininess = 1.0f;

    //p2DImposterQuad->friendlyName = "2D Quad Imposter";
    //p2DImposterQuad->scale = 20.0f;
    //p2DImposterQuad->position.x = 3.0f;
    //p2DImposterQuad->position.y = 3.0f;

    //p2DImposterQuad->textureName[0] = "24taylor-notebook3-superJumbo.bmp";
    //p2DImposterQuad->textureName[1] = "parabellumcover.0.bmp";      // John Wick
    //p2DImposterQuad->textureName[2] = "jeuusd992wd41.bmp";          // Duck with wild hair

    //p2DImposterQuad->textureMixingRatio[0] = 1.0f;
    //p2DImposterQuad->textureMixingRatio[1] = 0.0f;
    //p2DImposterQuad->textureMixingRatio[2] = 0.0f;
    //p2DImposterQuad->isWireframe = true;
     //p2DImposterQuad->bDontLight = true;

   // p2DImposterQuad->bIsVisible = false;

    //vec_pMeshesToDraw.push_back(p2DImposterQuad);

    // Big flat mesh 
    cMeshObject* pBigMesh = new cMeshObject();
    pBigMesh->meshName = "assets/models/Big_Flat_Mesh_xyz_n_uv.ply";
    pBigMesh->friendlyName = "BigFlatMesh";
    pBigMesh->textureName[0] = "NvF5e_heightMap.bmp";
    pBigMesh->textureMixingRatio[0] = 1.0f;
    pBigMesh->position.y = -10.0f;
    pBigMesh->bIsVisible = false;
    vec_pMeshesToDraw.push_back(pBigMesh);


    //    toyTruck2.diffuseColour = glm::vec3(1.0f, 0.0f, 0.0f);


    // SPace interiors
    ::g_pSkySphere = new cMeshObject();
    ::g_pSkySphere->meshName = "assets/models/Isoshphere_smooth_inverted_normals_xyz_n_uv.ply";
    ::g_pSkySphere->friendlyName = "Sky Sphere";
    ::g_pSkySphere->textureName[0] = "24taylor-notebook3-superJumbo.bmp";
    ::g_pSkySphere->textureMixingRatio[0] = 1.0f;
    ::g_pSkySphere->scale = 10.0f;
    //    pSkySphere->bIsVisible = false;
    //    vec_pMeshesToDraw.push_back(pSkySphere);



    // Since we are using pointers, we can handle the debug objects differently.
    // Now we can re-use this same object and draw the sphere over and over, changing it slightly.
//    cMeshObject* pDebugSphere = new cMeshObject();
////    pDebugSphere->meshName = "assets/models/Smooth_UV_Sphere_xyz_n.ply";
//    pDebugSphere->meshName = "assets/models/Smooth_UV_Sphere_xyz_n.ply";
//    pDebugSphere->diffuseColour = glm::vec3(1.0f, 1.0f, 1.0f);
//    pDebugSphere->isWireframe = true;
//    pDebugSphere->friendlyName = "DebugSphere";
//    pDebugSphere->bDontLight = true;
//    pDebugSphere->bIsVisible = false;       // **** NOTE THAT IT'S INVISIBLE ****
//    vec_pMeshesToDraw.push_back(pDebugSphere);





    // Object, Meshname , Colour , Position, Orientarion , Scale, Friendly name , is wire , don't light
    cMeshObject* shark = new cMeshObject();
    objectLoader(vec_pMeshesToDraw, shark, "assets/models/shark.ply", glm::vec3(111 / 255.0f, 114 / 255.0f, 135 / 255.0f),
        glm::vec3(-10.0f, 10.5f, 6.5f), glm::vec3(270.0f, 0.0f, 130.0f), 2.8f, "shark");
    shark->textureName[0] = "rock.bmp";
    shark->textureMixingRatio[0] = 1.0f;


    cMeshObject* Seafloor = new cMeshObject();
    objectLoader(vec_pMeshesToDraw, Seafloor, "assets/models/Seafloor_xyz_n.ply", glm::vec3(107 / 255.0f, 92 / 255.0f, 63 / 255.0f),
        glm::vec3(0.0f, -10.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f), 1.0f, "Seafloor");
    Seafloor->textureName[0] = "sand.bmp"; 
    Seafloor->textureMixingRatio[0] = 1.0f; 

    cMeshObject* Shipwreck = new cMeshObject();
    objectLoader(vec_pMeshesToDraw, Shipwreck, "assets/models/Shipwreck_xyz_n.ply", glm::vec3(107 / 255.0f, 68 / 255.0f, 54 / 255.0f),
        glm::vec3(-46.0f, -7.5f, 12.5f), glm::vec3(0.0f, 0.0f, 30.0f), 1.0f, "Shipwreck");
    Shipwreck->textureName[0] = "wood.bmp";
    Shipwreck->textureMixingRatio[0] = 1.0f; 
  
    // Object, Meshname , Colour , Position, Orientarion , Scale, Friendly name , is wire , don't light
    cMeshObject* BlueWhale = new cMeshObject();
    objectLoader(vec_pMeshesToDraw, BlueWhale,"assets/models/BlueWhale_xyz_n.ply", glm::vec3(3 / 255.0f, 14 / 255.0f, 84 / 255.0f),
        glm::vec3(-133.5, 22.0f, -59.0f), glm::vec3(282.5f, 10.5f, 310.0f), 85.0f, "BlueWhale");
    BlueWhale->textureName[0] = "whale.bmp";
    BlueWhale->textureMixingRatio[0] = 1.0f;



    // Object, Meshname , Colour , Position, Orientarion , Scale, Friendly name , is wire , don't light
    cMeshObject* Rock_Arch = new cMeshObject();
    objectLoader(vec_pMeshesToDraw, Rock_Arch,"assets/models/Rock_Arch_01.ply", glm::vec3(56 / 255.0f, 34 / 255.0f, 3 / 255.0f),
        glm::vec3(-21.0f, -3.0f, 16.5f), glm::vec3(7.5f, 250.5f, 0.0f), 1.0f, "Rock_Arch");
    Rock_Arch->textureName[0] = "rock.bmp";
    Rock_Arch->textureMixingRatio[0] = 1.0f;


    // Object, Meshname , Colour , Position, Orientarion , Scale, Friendly name , is wire , don't light
    cMeshObject* Skull = new cMeshObject();
    objectLoader(vec_pMeshesToDraw, Skull, "assets/models/Skull.ply", glm::vec3(120 / 255.0f, 120 / 255.0f, 120 / 255.0f),
        glm::vec3(-36.5f, -6.5f, -23.5f), glm::vec3(171.0f, 277.5f, 206.5f), 5.5f, "Skull");

    // Object, Meshname , Colour , Position, Orientarion , Scale, Friendly name , is wire , don't light
    cMeshObject* Stack_05 = new cMeshObject();
    objectLoader(vec_pMeshesToDraw, Stack_05, "assets/models/Stack_05.ply", glm::vec3(250 / 255.0f, 236 / 255.0f, 147 / 255.0f),
        glm::vec3(-66.5f, -7.0f, -33.5f), glm::vec3(0.0f, 0.0f, 0.0f), 5.0f, "Stack_05");


    // Object, Meshname , Colour , Position, Orientarion , Scale, Friendly name , is wire , don't light
    cMeshObject* Fishing_Crate_01 = new cMeshObject();
    objectLoader(vec_pMeshesToDraw , Fishing_Crate_01, "assets/models/Fishing_Crate_01.ply", glm::vec3(250 / 255.0f, 236 / 255.0f, 147 / 255.0f),
        glm::vec3(-49.0f, -7.0f, -30.0f), glm::vec3(30.0f, 0.0f, 0.0f), 5.0f, "Fishing_Crate_01");


    // Object, Meshname , Colour , Position, Orientarion , Scale, Friendly name , is wire , don't light
    cMeshObject* Debris_03 = new cMeshObject();
    objectLoader(vec_pMeshesToDraw , Debris_03, "assets/models/Debris_03.ply", glm::vec3(107 / 255.0f, 68 / 255.0f, 54 / 255.0f),
        glm::vec3(-31.5f, -4.2f, -17.5f), glm::vec3(0.0f, 0.0f, 13.0f), 3.5f, "Debris_03");
    Debris_03->textureName[0] = "wood.bmp";
    Debris_03->textureMixingRatio[0] = 1.0f;

    // Object, Meshname , Colour , Position, Orientarion , Scale, Friendly name , is wire , don't light
    cMeshObject* Debris_02 = new cMeshObject();
    objectLoader(vec_pMeshesToDraw , Debris_02, "assets/models/Debris_02.ply", glm::vec3(107 / 255.0f, 68 / 255.0f, 54 / 255.0f),
        glm::vec3(-67.0f, -4.2f, -15.5f), glm::vec3(0.0f, 0.0f, 170.0f), 2.5f, "Debris_02");
    Debris_02->textureName[0] = "wood.bmp";
    Debris_02->textureMixingRatio[0] = 1.0f;

    // Object, Meshname , Colour , Position, Orientarion , Scale, Friendly name , is wire , don't light
    cMeshObject* Debris = new cMeshObject();
    objectLoader(vec_pMeshesToDraw , Debris, "assets/models/Debris.ply", glm::vec3(107 / 255.0f, 68 / 255.0f, 54 / 255.0f),
        glm::vec3(-31.0f, -4.0f, 7.5f), glm::vec3(5.5f, 6.0f, 11.5f), 4.0f, "Debris");
    Debris->textureName[0] = "wood.bmp";
    Debris->textureMixingRatio[0] = 1.0f;


    // Object, Meshname , Colour , Position, Orientarion , Scale, Friendly name , is wire , don't light
    cMeshObject* Cannon = new cMeshObject();
    objectLoader(vec_pMeshesToDraw , Cannon, "assets/models/Cannon.ply", glm::vec3(0.0f, 0.0f, 0.0f),
        glm::vec3(-21.0f, -4.5f, -33.5f), glm::vec3(195.0f, 32.0f, 49.0f), 2.5f, "Cannon");


    // Object, Meshname , Colour , Position, Orientarion , Scale, Friendly name , is wire , don't light
    cMeshObject* Barrel = new cMeshObject();
    objectLoader(vec_pMeshesToDraw , Barrel, "assets/models/Barrel.ply", glm::vec3(107 / 255.0f, 68 / 255.0f, 54 / 255.0f),
        glm::vec3(-30.0f, -3.5f, -9.5f), glm::vec3(105.0f, 0.0f, 0.0f), 3.5f, "Barrel");
    Barrel->textureName[0] = "wood.bmp";
    Barrel->textureMixingRatio[0] = 1.0f;


    // Object, Meshname , Colour , Position, Orientarion , Scale, Friendly name , is wire , don't light
    cMeshObject* Anchor = new cMeshObject();
    objectLoader(vec_pMeshesToDraw ,Anchor, "assets/models/Anchor.ply", glm::vec3(220 / 255.0f, 220 / 255.0f, 220 / 255.0f),
        glm::vec3(-32.5f, -6.5f, 31.0f), glm::vec3(77.0f, 6.0f, 375.5f), 5.5f, "Anchor");


    // Object, Meshname , Colour , Position, Orientarion , Scale, Friendly name , is wire , don't light
    cMeshObject* Bottle = new cMeshObject();
    objectLoader(vec_pMeshesToDraw ,Bottle, "assets/models/Bottle.ply", glm::vec3(220 / 255.0f, 206 / 255.0f, 3 / 255.0f),
        glm::vec3(-13.5f, -4.5f, 2.0f), glm::vec3(30.0f, 0.0f, 0.0f), 2.5f, "Bottle");



    cMeshObject* Plants_02_1 = new cMeshObject();
    objectLoader(vec_pMeshesToDraw , Plants_02_1, "assets/models/Plants_02.ply", glm::vec3(3 / 255.0f, 206 / 255.0f, 3 / 255.0f),
        glm::vec3(-3.5f, -2.5f, -4.5f), glm::vec3(0.0f, 0.0f, 0.0f), 2.0f, "Plants_02");
    Plants_02_1->textureName[0] = "plant2.bmp";
    Plants_02_1->textureMixingRatio[0] = 1.0f;


    cMeshObject* seaweed[20];
    for (int i = 0; i < 20; i++) {
        seaweed[i] = new cMeshObject();
        objectLoader(vec_pMeshesToDraw , seaweed[i], "assets/models/seaweed.ply", glm::vec3(41 / 255.0f, 115 / 255.0f, 26 / 255.0f),
            glm::vec3(-48.5 + (rand() % 68), -5.5f, -20.0f + (rand() % 68)), glm::vec3(0.0f, (rand() % 365) * 1.0f, 0.0f), 0.3f, "seaweed");
        seaweed[i]->textureName[0] = "plant3.bmp";
        seaweed[i]->textureMixingRatio[0] = 1.0f;
    }


    cMeshObject* plant[8];
    for (int i = 0; i < 8; i++) {
        plant[i] =  new cMeshObject();
        objectLoader(vec_pMeshesToDraw , plant[i], "assets/models/plant.ply", glm::vec3(130 / 255.0f, 1.0f, 130 / 255.0f),
            glm::vec3(-38.5 + (rand() % 18), -5.5f, 2.5f + (rand() % 28)), glm::vec3(0.0f, (rand() % 365) * 1.0f, 0.0f), 3.0f, "plant");
        plant[i]->textureName[0] = "plant2.bmp";
        plant[i]->textureMixingRatio[0] = 1.0f;
    }

    cMeshObject* Plants_03[5];
    for (int i = 0; i < 5; i++) {
        Plants_03[i] = new cMeshObject();
        objectLoader(vec_pMeshesToDraw ,  Plants_03[i], "assets/models/Plants_03.ply", glm::vec3(30 / 255.0f, 255 / 255.0f, 30 / 255.0f),
            glm::vec3(-28.5 + (rand() % 18), -5.8f, 18.5f + (rand() % 28)), glm::vec3(0.0f, (rand() % 365) * 1.0f, 0.0f), 2.9, "Plants_03");
        Plants_03[i]->textureName[0] = "plant.bmp";
        Plants_03[i]->textureMixingRatio[0] = 1.0f;
    }


    cMeshObject* Plants_02[3];
    for (int i = 0; i < 3; i++) {
        Plants_02[i] = new cMeshObject();
        objectLoader(vec_pMeshesToDraw , Plants_02[i], "assets/models/Plants_02.ply", glm::vec3(3 / 255.0f, 206 / 255.0f, 3 / 255.0f),
            glm::vec3(-18.5 + (rand() % 15), -3.8f, -18.5f + (rand() % 15)), glm::vec3(0.0f, (rand() % 365) * 1.0f, 0.0f), 1.5, "Plants_02");
        Plants_02[i]->textureName[0] = "plant3.bmp";
        Plants_02[i]->textureMixingRatio[0] = 1.0f;
    }

    cMeshObject* Grass_02[2];
    for (int i = 0; i < 2; i++) {
        Grass_02[i] = new cMeshObject();
        objectLoader(vec_pMeshesToDraw , Grass_02[i], "assets/models/Grass_02.ply", glm::vec3(33 / 255.0f, 166 / 255.0f, 3 / 255.0f),
            glm::vec3(-27.5f + (rand() % 40), -4.5f, -17.0f + (rand() % 40)), glm::vec3(0.0f, (rand() % 365) * 1.0f, 0.0f), 1.5, "Grass_02");
        Grass_02[i]->textureName[0] = "plant2.bmp";
        Grass_02[i]->textureMixingRatio[0] = 1.0f;
    }


    // Object, Meshname , Colour , Position, Orientarion , Scale, Friendly name , is wire , don't light
    cMeshObject* Grass_01[4];
    for (int i = 0; i < 4; i++) {
        Grass_01[i] = new cMeshObject();
        objectLoader(vec_pMeshesToDraw , Grass_01[i], "assets/models/Grass_01.ply", glm::vec3(41 / 255.0f, 222 / 255.0f, 3 / 255.0f),
            glm::vec3(-17.5f + (rand() % 40), -5.3f, -17.0f + (rand() % 40)), glm::vec3(0.0f, (rand() % 365) * 1.0f, 0.0f), 2.5, "Grass_01");
        Grass_01[i]->textureName[0] = "plant.bmp";
        Grass_01[i]->textureMixingRatio[0] = 1.0f;
    }


    // Object, Meshname , Colour , Position, Orientarion , Scale, Friendly name , is wire , don't light
    cMeshObject* Rock_Skull = new cMeshObject();
    objectLoader(vec_pMeshesToDraw , Rock_Skull, "assets/models/Rock_Skull_01.ply", glm::vec3(100 / 255.0f, 100 / 255.0f, 10 / 255.0f),
        glm::vec3(-4.0f, -4.0f, -5.0f), glm::vec3(0.0f, 64.5f, 0.0f), 0.2f, "Rock_Skull");
    Rock_Skull->textureName[0] = "rock.bmp";
    Rock_Skull->textureMixingRatio[0] = 1.0f; 

    // Object, Meshname , Colour , Position, Orientarion , Scale, Friendly name , is wire , don't light
    cMeshObject* Rock_02[20];
    for (int i = 0; i < 20; i++) {
        Rock_02[i] = new cMeshObject();
        objectLoader(vec_pMeshesToDraw , Rock_02[i], "assets/models/SM_Env_Rock_02.ply", glm::vec3(0.9f, 0.8f, 0.7f),
            glm::vec3((rand() % 100) - 70, -6.0f, (rand() % 100) - 50), glm::vec3(0.0f, (rand() % 365) * 1.0f, 0.0f), (rand() % 3) * 0.1f, "rock2");
        Rock_02[i]->textureName[0] = "rock.bmp";
        Rock_02[i]->textureMixingRatio[0] = 1.0f;
    }

    // Object, Meshname , Colour , Position, Orientarion , Scale, Friendly name , is wire , don't light
    cMeshObject* Rock_03[20];
    for (int i = 0; i < 20; i++) {
        Rock_03[i] = new cMeshObject();
        objectLoader(vec_pMeshesToDraw , Rock_03[i], "assets/models/SM_Env_Rock_03.ply", glm::vec3(0.8f, 0.9f, 0.9f),
            glm::vec3((rand() % 100) - 70, -6.0f, (rand() % 100) - 50), glm::vec3(0.0f, (rand() % 365) * 1.0f, 0.0f), (rand() % 3) * 0.1f, "rock3");
        Rock_03[i]->textureName[0] = "rock.bmp";
        Rock_03[i]->textureMixingRatio[0] = 1.0f;
    }

    // Object, Meshname , Colour , Position, Orientarion , Scale, Friendly name , is wire , don't light
    cMeshObject* Rock_01[20];
    for (int i = 0; i < 20; i++) {
        Rock_01[i] = new cMeshObject();
        objectLoader(vec_pMeshesToDraw , Rock_01[i], "assets/models/SM_Env_Rock_01.ply", glm::vec3(0.9f, 0.9f, 0.9f),
            glm::vec3((rand() % 100) - 70, -6.0f, (rand() % 100) - 50), glm::vec3(0.0f, (rand() % 365) * 1.0f, 0.0f), (rand() % 3) * 0.1f, "rock1");
        Rock_01[i]->textureName[0] = "rock.bmp";
        Rock_01[i]->textureMixingRatio[0] = 1.0f;
    }

    // Object, Meshname , Colour , Position, Orientarion , Scale, Friendly name , is wire , don't light
    cMeshObject* TropicalFish[18];
    for (int i = 0; i < 18; i++) {
        TropicalFish[i] = new cMeshObject();
        objectLoader(vec_pMeshesToDraw , TropicalFish[i], "assets/models/TropicalFish01_1_xyz.ply", glm::vec3((rand() % 10) / 10.0, (rand() % 10) / 10.0, (rand() % 10) / 10.0),
            glm::vec3(-36.4f + (rand() % 10) * 3.0, 0.0f + (rand() % 10), -1.65f + (rand() % 10) * 3.0), glm::vec3(0.0f, (rand() % 365) * 1.0f, 0.0f), 1.0f, "TropicalFish");
        TropicalFish[i]->textureName[0] = "tropical_fish1.bmp";
        TropicalFish[i]->textureMixingRatio[0] = 1.0f;
    }

    // Object, Meshname , Colour , Position, Orientarion , Scale, Friendly name , is wire , don't light
    cMeshObject* cod[10];
    for (int i = 0; i < 10; i++) {
        cod[i] = new cMeshObject();
        objectLoader(vec_pMeshesToDraw , cod[i], "assets/models/PacificCod_xyz.ply", glm::vec3(0.1f, 1.0f, 1.0f),
            glm::vec3(-31.6f + (rand() % 10) / 2.0, 0.2f + (rand() % 10) / 5.0, 16.65f + (rand() % 10) / 2.0), glm::vec3(90.0f, 0.0f, 15.0f), 2.0f, "Cod");
    }

    // Object, Meshname , Colour , Position, Orientarion , Scale, Friendly name , is wire , don't light
    cMeshObject* Octopus = new cMeshObject();
    objectLoader(vec_pMeshesToDraw , Octopus, "assets/models/Santa Octopus.ply", glm::vec3(1.0f, 0.0f, 0.0f),
        glm::vec3(-8.0f, -3.5f, 6.5f), glm::vec3(0.0f, 119.0f, 0.0f), 0.7f, "Octopus");


    // Object, Meshname , Colour , Position, Orientarion , Scale, Friendly name , is wire , don't light
    cMeshObject* TropicalFish2[18];
    for (int i = 0; i < 18; i++) {
        TropicalFish2[i] = new cMeshObject();
        objectLoader(vec_pMeshesToDraw , TropicalFish2[i], "assets/models/TropicalFish01_1_xyz.ply", glm::vec3(0.1f, 1.0f, 0.1f),
            glm::vec3(-36.4f + (rand() % 10), 0.0f + (rand() % 10), -8.65f + (rand() % 10)), glm::vec3(0.0f, 0.0f, 15.0f), 1.0f, "TropicalFish");
        TropicalFish2[i]->textureName[0] = "tropical_fish2.bmp";
        TropicalFish2[i]->textureMixingRatio[0] = 1.0f;
    }


    // Object, Meshname , Colour , Position, Orientarion , Scale, Friendly name , is wire , don't light
    cMeshObject* fishcluster = new cMeshObject();
    objectLoader(vec_pMeshesToDraw , fishcluster, "assets/models/fishcluster_xyz.ply", glm::vec3(1.0f, 1.0f, 0.0f),
        glm::vec3(-10.5f, 3.0f, 1.0f), glm::vec3(282.5f, 10.5f, 310.0f), 1.0f, "fishcluster1");
    fishcluster->textureName[0] = "tropical_fish3.bmp";
    fishcluster->textureMixingRatio[0] = 1.0f;



    // Object, Meshname , Colour , Position, Orientarion , Scale, Friendly name , is wire , don't light
    cMeshObject* schoolOfFishArray[35];
    for (int i = 0; i < 35; i++) {
        schoolOfFishArray[i] = new cMeshObject();
        objectLoader(vec_pMeshesToDraw , schoolOfFishArray[i], "assets/models/fish.ply", glm::vec3(242 / 255.0f, 27 / 255.0f, 219 / 255.0f),
            glm::vec3(-24.5f + (rand() % 10) / 2.0, -2.5f + (rand() % 10) / 2.0, -10.5f + (rand() % 10) / 2.0), glm::vec3(268.0f, 0.0f, 15.0f), 1.0f, "SchoolOffish");
        schoolOfFishArray[i]->textureName[0] = "tropical_fish3.bmp";
        schoolOfFishArray[i]->textureMixingRatio[0] = 1.0f;
    }


    // Object, Meshname , Colour , Position, Orientarion , Scale, Friendly name , is wire , don't light
    cMeshObject* JellyfishArray[5];
    for (int i = 0; i < 5; i++) {
        JellyfishArray[i] = new cMeshObject();
        objectLoader(vec_pMeshesToDraw, JellyfishArray[i], "assets/models/Jellyfish_xyz.ply", glm::vec3(242 / 255.0f, 94 / 255.0f, 219 / 255.0f),
            glm::vec3(-28.4f + (rand() % 10) / 7.0, 7.0f + (rand() % 10) / 7.0, 4.65f + (rand() % 10) / 7.0), glm::vec3(268.0f, 0.0f, 15.0f), 0.25f, "jellyfish");
        JellyfishArray[i]->textureName[0] = "pink.bmp";
        JellyfishArray[i]->textureMixingRatio[0] = 1.0f;
        JellyfishArray[i]->alphaTransparency = 0.5;
    }

    // Object, Meshname , Colour , Position, Orientarion , Scale, Friendly name , is wire , don't light
    cMeshObject* Ocean = new cMeshObject();
    objectLoader(vec_pMeshesToDraw, Ocean, "assets/models/Ocean_xyz_n.ply", glm::vec3(1.0f, 1.0f, 1.0f),
        glm::vec3(0.0f, 38.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f), 500.0f, "Ocean");
    Ocean->textureName[0] = "water_texture.bmp";
    Ocean->textureMixingRatio[0] = 1.0f;
    Ocean->specularPower_or_shininess = 50.0f; // from outside water is shinie ....
    Ocean->alphaTransparency = 0.7f;
    
    // Object, Meshname , Colour , Position, Orientarion , Scale, Friendly name , is wire , don't light
    cMeshObject* Ocean_reverse = new cMeshObject();
    objectLoader(vec_pMeshesToDraw, Ocean_reverse, "assets/models/inverted_Ocean_xyz_n.ply", glm::vec3(1.0f, 1.0f, 1.0f),
        glm::vec3(0.0f, 38.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f), 500.0f, "Ocean_reversed");
    Ocean_reverse->textureName[0] = "water_texture.bmp";
    Ocean_reverse->textureMixingRatio[0] = 1.0f;
    Ocean_reverse->specularPower_or_shininess = 1.0f;
    Ocean_reverse->alphaTransparency = 0.7f;

    


    //cMeshObject* smallSphereLightCentre = new cMeshObject();
    //objectLoader(vec_pMeshesToDraw , smallSphereLightCentre, "assets/models/Smooth_UV_Sphere_xyz_n.ply", glm::vec3(1.0f, 1.0f, 1.0f),
    //    glm::vec3(1.0f, 1.0f, 1.0f), glm::vec3(1.0f, 1.0f, 1.0f), 1.0f, "lightCentre", false, true);


    return ! bAnyErrors;
}