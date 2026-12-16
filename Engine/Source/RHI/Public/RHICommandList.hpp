

class RHICommandList
{
public:
    virtual ~RHICommandList();

    virtual void begin();
    virtual void end();


    void set_vertex_input();
    void set_viewport(int, int);
    void set_scissor(int, int);

    
    virtual void set_cull_mode();
    virtual void set_front_face();
    virtual void set_polygon_mode();
    virtual void set_topology();
    void set_primitive_restart();
    void set_alpha_to_coverage();
    void set_stencil_test();

    virtual void set_sample_mask();

    virtual void set_color_blend();
    virtual void set_color_write();

    virtual void set_depth_bias();
    virtual void set_depth_test();
    virtual void set_depth_write();
    virtual void set_depth_compare_op();


    // virtual void bind_vertex_buffers(const BufferPtr &, VkDeviceSize);
    // virtual void bind_vertex_buffers(const Buffer &, VkDeviceSize);
    // virtual void bind_vertex_buffers(uint32_t, std::span<const Buffer>);
    // virtual void bind_index_buffers(const BufferPtr &);
    // virtual void bind_index_buffers(const Buffer &);
    // virtual void bind_index_buffers(uint32_t, std::span<const Buffer>);

    void bind_shader();
    
    void draw();
    void draw_indexed();
};