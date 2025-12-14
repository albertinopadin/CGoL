# Install dependencies:
sudo apt install cmake libglu1-mesa-dev freeglut3-dev mesa-common-dev glew-utils libglew2.2 libglfw3 libomp-dev

# Copy files if not present:
sudo mkdir -p /usr/include/GL
sudo cp -u dependencies/include/GL/glew.h /usr/include/GL/
sudo mkdir -p /usr/include/GLFW
sudo cp -u dependencies/include/GLFW/glfw3.h /usr/include/GLFW/
sudo cp -u dependencies/include/GLFW/glfw3native.h /usr/include/GLFW/

# Make build directory:
mkdir -p build