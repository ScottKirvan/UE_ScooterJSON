import { defineConfig } from 'vitepress'

export default defineConfig({
  title: "UE_ScooterJSON",
  description: "JSON and File IO Blueprint nodes for Unreal Engine",
  base: '/UE_ScooterJSON/',
  themeConfig: {
    nav: [
      { text: 'Home', link: '/' },
      { text: 'User Guide', link: '/guide/' },
      { text: 'GitHub', link: 'https://github.com/ScottKirvan/UE_ScooterJSON' }
    ],
    sidebar: {
      '/guide/': [
        {
          text: 'User Guide',
          items: [
            { text: 'Overview', link: '/guide/' },
            { text: 'Installing and Enabling', link: '/guide/installing' },
            { text: 'Moving from Scooter Utilities', link: '/guide/migrating' }
          ]
        },
        {
          text: 'Blueprint Nodes',
          items: [
            { text: 'JSON Overview', link: '/guide/blueprint-nodes/json/' },
            { text: 'JSON Creation Nodes', link: '/guide/blueprint-nodes/json/creation' },
            { text: 'JSON Parsing Nodes', link: '/guide/blueprint-nodes/json/parsing' },
            { text: 'JSON Examples', link: '/guide/blueprint-nodes/json/examples' },
            { text: 'File IO', link: '/guide/blueprint-nodes/file-io' }
          ]
        },
        {
          text: 'C++ and Python',
          items: [
            { text: 'C++ Reference', link: '/guide/cpp/' },
            { text: 'JSON C++', link: '/guide/cpp/json' },
            { text: 'File IO C++', link: '/guide/cpp/file-io' },
            { text: 'Python Scripting', link: '/guide/python' }
          ]
        }
      ]
    },
    outline: {
      level: [2, 3],
      label: 'On this page'
    },
    search: {
      provider: 'local'
    },
    socialLinks: [
      { icon: 'github', link: 'https://github.com/ScottKirvan/UE_ScooterJSON' },
      { icon: 'discord', link: 'https://discord.gg/TN6XJSNK5Y' }
    ],
    footer: {
      message: 'Released under the MIT License.',
      copyright: 'Copyright © Scott Kirvan'
    }
  }
})
