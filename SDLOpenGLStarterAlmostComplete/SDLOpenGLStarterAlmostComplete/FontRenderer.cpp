#include <glm/glm.hpp>
#include <glm/matrix.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "FontRenderer.h"
#include "ShaderUtils.h"

namespace GE {


    void FontRendererFT::init()
    {
        // 6. Initialise freetype library


        // 7. Load the font from which we'll create textures for each character


        // Create the font shaders.  This have some similarities with
        // GUI shaders where they use an ortho camera
        setupShaders();

        // 8. Define the size of the font


        // 9. Disable byte alignment.  Necessary because the textures
        // only use the red channel which is 1 byte


        // 10. Create textures for characters 32 to 128.
        // Characters are represented by a number code the most well
        // known is ASCII.  See this table for a full list of codes https://www.asciitable.com/
        // 32 is space, 33 is !, 34 is " and so on.

        {
            // 11. load character glyph 


            // 12. generate texture


            // set texture options


            // 13. now store character for later use


            // 14. Add the Character to the map for looking up later


        }

        // 15. Generate the vertex buffer


        // Allocate space for buffer but don't specify initial values


        // 16. Free up font resources used


    }

    void FontRendererFT::RenderText(std::string text, float x, float y, float scale, glm::vec3 color)
    {
        // 17. Enable blending give the way the text is rendered
        // using the red channel as alpha


        // 18. Create an ortho projection based on the window size


        // 19. Setup the pipeline with the shaders to use and uniforms


        // 20. Go through characters in string to render


        {
            // 21. Find the Character data for the character being rendered


            // 22. Calculate the dimensions of the characters for updating
            // vertex buffer



            // update VBO for each character


            // 23. Update the vertex buffer with the vertices representing
            // the character dimensions. Basically, this is a quad.


            // 24. Bind texture


            // 25. Draw character


            // 26. Now advance cursors to the next glyph 
            // bitshift by 6 to get value in pixels (2^6 = 64)


        }

        // Release resources
        glBindVertexArray(0);
        glBindTexture(GL_TEXTURE_2D, 0);
        glUseProgram(NULL);

        glDisable(GL_BLEND);
    }

    void FontRendererFT::setupShaders()
    {
        // New! Load shader source from files.  Need the new ShaderUtils files
        std::string v_shader_source = loadShaderSourceCode("fontrenderft.vert");
        std::string f_shader_source = loadShaderSourceCode("fontrenderft.frag");

        // Due to the unique way OpenGL handles shader source, OpenGL expects
        // an array of strings.  In this case, create an array of the
        // loaded source code strings and pass to compileProgram for compilation
        const GLchar* v_source_array[] = { v_shader_source.c_str() };
        const GLchar* f_source_array[] = { f_shader_source.c_str() };

        // Compile shaders into a program
        if (!compileProgram(v_source_array, f_source_array, &programId)) {
            std::cerr << "Problem building FontRender FT program.  Check console log for more information." << std::endl;
        }

        vertexLocation = glGetAttribLocation(programId, "vertex");

        projMatId = glGetUniformLocation(programId, "projectionMatrix");
        samplerId = glGetUniformLocation(programId, "text");
        textColourId = glGetUniformLocation(programId, "textColour");
    }
}