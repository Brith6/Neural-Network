import { defineConfig } from 'vitepress'

// https://vitepress.dev/reference/site-config
export default defineConfig({
  title: "MyTorch",
  description: "A C++ Neural Network Library for Chess Analysis",
  themeConfig: {
    // https://vitepress.dev/reference/default-theme-config
    nav: [
      { text: 'Home', link: '/' },
      { text: 'Guide', link: '/getting-started' },
      { text: 'API', link: '/api-reference' }
    ],

    sidebar: [
      {
        text: 'Introduction',
        items: [
          { text: 'Getting Started', link: '/getting-started' },
          { text: 'How it Works', link: '/neural-network-basics' },
          { text: 'Architecture', link: '/architecture' }
        ]
      },
      {
        text: 'Usage',
        items: [
          { text: 'Generator', link: '/generator' },
          { text: 'Analyzer', link: '/analyzer' }
        ]
      }
    ],

    socialLinks: [
      { icon: 'github', link: 'https://github.com/EpitechPGE3-2025/G-CNA-500-COT-5-1-neuralnetwork-32' }
    ]
  }
})
