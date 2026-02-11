
#include "Texture.h"
#include "stb_image.h"
#include <cassert>
#include <iostream>


 Texture::Texture(const std::string& fileName) {

	int width;
	int height;
	int noOfImgComponents; 

	unsigned char* imageData = stbi_load((fileName).c_str(), &width, &height, &noOfImgComponents, 4);//4 is the required components


	if (imageData == NULL) {
		std::cerr << "texture load failed" << fileName << std::endl;

	}

	//generate the buffer to store the texture

	glGenTextures(1, &textureHandler); // no of and address of textures

	//bind texture

	glBindTexture(GL_TEXTURE_2D, textureHandler); //bind texture & define type & specify texture we're working with

	//Control wrapping and linear filtering
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT); //wrap texture outside width
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT); // Wrap texture outside height 
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR); // linear filtering for minification( texture is smaller
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR); // linear filtering for magnification (texture is larger)


	//Send to GPU

	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, imageData);

	//Target, Mipmapping level, pixel format, width, height, border size, input format, data type of texture, our images data

	//Delete the data from CPU

	stbi_image_free(imageData);


}

 Texture::~Texture() {

	 glDeleteTextures(1, &textureHandler);
 }

 void Texture::Bind(unsigned int unit) {

	 //check if we are working with one of the textures

	 assert(unit >= 0 && unit <= 31);

	 //set active texture and bind it

	 glActiveTexture(GL_TEXTURE0 + unit);

	 glBindTexture(GL_TEXTURE_2D, textureHandler); 

 }