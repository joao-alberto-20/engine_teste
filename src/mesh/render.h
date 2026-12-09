#ifndef RENDER
#define RENDER
#include<vector>
class render{
    public:
    unsigned int vao, vbo;
    std::vector<float> mesh{
            //position            color
        0.0f, 0.6f, 1.0f,   0.0f, 1.0f, 0.0f,//vector 1
        -0.2f, 0.3f, 1.0f,  0.0f, 0.5f, 0.0f,
        0.2f, 0.3f, 1.0f,   0.0f, 0.5f, 0.0f,
        //
        -0.6f, -0.6f, 0.0f, 1.0f, 0.0f, 0.0f,
        -0.6f, -0.9f, 0.0f, 0.5f, 0.0f, 0.0f,
        0.6f, -0.9f, 0.0f,  0.5f, 0.0f, 0.0f,
        //
        -0.6f, -0.6f, 0.0f, 1.0f, 0.0f, 0.0f,
        0.6f, -0.6f, 0.0f,  1.0f, 0.0f, 0.0f,
        0.6f, -0.9f, 0.0f,  0.5f, 0.0f, 0.0f
        };
    render(){
        glGenVertexArrays(1, &vao);
        glGenBuffers(1, &vbo);
        glBindVertexArray(vao);
        glBindBuffer(GL_ARRAY_BUFFER, vbo);
        glBufferData(GL_ARRAY_BUFFER, mesh.size()*sizeof(float),mesh.data(), GL_DYNAMIC_DRAW);
        //vertex
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6*sizeof(float), (void*)0);
        glEnableVertexAttribArray(0);
        //color
        glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6*sizeof(float), (void*)(3*sizeof(float)));
        glEnableVertexAttribArray(1);
        glBindBuffer(GL_ARRAY_BUFFER, 0);
        glBindVertexArray(0);
    }
    void update(float a){
        //percore o vector mesh; i=ponto de refencia*quantidade de valores de floats na linha+1 para atualizar o Y
        for(int i=0; i<3; i++){
            if(mesh[6*1+1]>=mesh[6*3+1] && mesh[6*2+1]>=mesh[6*3+1]){
                mesh[i*6+1]-=a;
            }
        }
        glBindBuffer(GL_ARRAY_BUFFER, vbo);
        glBufferSubData(GL_ARRAY_BUFFER, 0, mesh.size()*sizeof(float), mesh.data());
        glBindBuffer(GL_ARRAY_BUFFER, 0);
    }
    void r_r(){
        glBindVertexArray(vao);
        glDrawArrays(GL_TRIANGLES, 0, 9);
        glBindVertexArray(0);
    }
    void reset(){
        mesh[1]=0.6f; mesh[7]=0.3f; mesh[13]=0.3f;
        glBindBuffer(GL_ARRAY_BUFFER, vbo);
        glBufferSubData(GL_ARRAY_BUFFER, 00, mesh.size()*sizeof(float), mesh.data());
        glBindBuffer(GL_ARRAY_BUFFER, 0);
    }
};
#endif