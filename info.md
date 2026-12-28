
    // {
    //     VkViewport viewport{};
    //     viewport.x = 0.0f;
    //     viewport.y = 0.0f;
    //     viewport.width = static_cast<float>(m_swapchain->get_width());
    //     viewport.height = static_cast<float>(m_swapchain->get_height());
    //     viewport.minDepth = 0.0f;
    //     viewport.maxDepth = 1.0f;

    //     VkRect2D scissor{};
    //     scissor.offset = { 0, 0 };
    //     scissor.extent = {
    //         m_swapchain->get_width(),
    //         m_swapchain->get_height()
    //     };

    //     vkCmdSetViewport(m_frame_resources[frame_index].s_cmd_list->get_buffer(), 0, 1, &viewport);
    //     vkCmdSetScissor(m_frame_resources[frame_index].s_cmd_list->get_buffer(), 0, 1, &scissor);
    // }